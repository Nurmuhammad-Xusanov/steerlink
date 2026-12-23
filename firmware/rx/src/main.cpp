/**
 * @file main.cpp
 * @brief SteerLink V5 Vehicle Controller (ESP32 + FreeRTOS).
 *
 * Modes:
 *   - SIM    (default at boot): drives directly from the analog joystick
 *            (HORZ = steering, VERT = throttle) so Wokwi simulation works
 *            out of the box.
 *   - SERIAL: accepts SteerLink binary frames (protocol/steerlink_protocol.h)
 *            OR human-readable CLI commands over 115200 baud UART.
 *
 * Press the joystick button (GPIO 19) or send "MODE:SIM" / "MODE:SERIAL"
 * to switch modes anytime.
 */

#include <Arduino.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "motor_driver.h"
#include "oled_display.h"
#include "steering.h"
#include "steerlink_protocol.h"
#include "ultrasonic.h"

namespace {

// ─── Hardware Subsystems ──────────────────────────────────────────────────────
SteeringController g_steering;
MotorDriver        g_motors;
UltrasonicSensor   g_ultrasonic;
OledDisplay        g_oled;

// ─── Shared State (protected by spinlock/mutex) ───────────────────────────────
SemaphoreHandle_t g_state_mtx = nullptr;

struct ControlState {
    bool     sim_mode        = true;
    bool     aeb_enabled     = true;
    bool     serial_armed    = true;
    bool     headlights      = false;
    bool     horn            = false;
    bool     estop           = false;
    bool     binary_telem    = false;

    float    cmd_steer_deg   = 0.0f;
    float    cmd_throttle    = 0.0f;
    uint32_t last_cmd_ms     = 0;

    uint16_t distance_cm     = 400;
    uint8_t  tx_seq          = 0;

    TelemetrySnapshot snap   = {};
};

ControlState g_state;
sl_parser_t  g_parser;
char         g_cli_buf[64];
size_t       g_cli_len = 0;

// ─── Helpers ──────────────────────────────────────────────────────────────────
float mapAdcSigned(int raw) {
    int centered = raw - sl_cfg::ADC_CENTER;
    if (abs(centered) <= sl_cfg::ADC_DEADZONE) {
        return 0.0f;
    }
    const float span = 2048.0f - static_cast<float>(sl_cfg::ADC_DEADZONE);
    const float mag = static_cast<float>(abs(centered) - sl_cfg::ADC_DEADZONE) / span;
    const float signed_norm = (centered > 0) ? mag : -mag;
    return constrain(signed_norm, -1.0f, 1.0f);
}

void printHelp() {
    Serial.println();
    Serial.println(F("=== SteerLink V5 CLI (115200 baud) ==="));
    Serial.println(F("  MODE:SIM | MODE:SERIAL  - Switch input mode"));
    Serial.println(F("  S:<deg>                 - Steering (-30..+30)"));
    Serial.println(F("  T:<pct>                 - Throttle (-100..+100)"));
    Serial.println(F("  ARM:0|1                 - Arm/disarm motor output"));
    Serial.println(F("  AEB:0|1                 - Enable/disable AEB"));
    Serial.println(F("  LIGHT:0|1               - Headlights on/off"));
    Serial.println(F("  HORN:0|1                - Horn on/off"));
    Serial.println(F("  STOP                    - Emergency stop"));
    Serial.println(F("  BIN:0|1                 - Binary telemetry on/off"));
    Serial.println(F("  STATUS                  - Print one-shot status"));
    Serial.println(F("  HELP                    - Show this menu"));
    Serial.println(F("======================================"));
}

void handleCliLine(char *line) {
    while (*line == ' ' || *line == '\t') ++line;
    if (*line == '\0') return;

    // Uppercase in place for case-insensitive matching
    for (char *p = line; *p; ++p) {
        if (*p >= 'a' && *p <= 'z') *p = static_cast<char>(*p - 32);
    }

    if (strcmp(line, "HELP") == 0) {
        printHelp();
        return;
    }

    if (xSemaphoreTake(g_state_mtx, pdMS_TO_TICKS(20)) != pdTRUE) return;

    if (strcmp(line, "STOP") == 0) {
        g_state.estop = true;
        g_state.cmd_throttle = 0.0f;
        Serial.println(F("[OK] E-STOP engaged"));
    } else if (strcmp(line, "MODE:SIM") == 0) {
        g_state.sim_mode = true;
        g_state.estop = false;
        Serial.println(F("[OK] Mode = SIM (Joystick)"));
    } else if (strcmp(line, "MODE:SERIAL") == 0) {
        g_state.sim_mode = false;
        g_state.estop = false;
        g_state.last_cmd_ms = millis();
        Serial.println(F("[OK] Mode = SERIAL"));
    } else if (strncmp(line, "S:", 2) == 0) {
        g_state.cmd_steer_deg = constrain(strtof(line + 2, nullptr),
                                          -sl_cfg::STEER_MAX_DEG, sl_cfg::STEER_MAX_DEG);
        g_state.last_cmd_ms = millis();
    } else if (strncmp(line, "T:", 2) == 0) {
        g_state.cmd_throttle = constrain(strtof(line + 2, nullptr), -100.0f, 100.0f);
        g_state.estop = false;
        g_state.last_cmd_ms = millis();
    } else if (strncmp(line, "ARM:", 4) == 0) {
        g_state.serial_armed = (atoi(line + 4) != 0);
        if (g_state.serial_armed) g_state.estop = false;
    } else if (strncmp(line, "AEB:", 4) == 0) {
        g_state.aeb_enabled = (atoi(line + 4) != 0);
    } else if (strncmp(line, "LIGHT:", 6) == 0) {
        g_state.headlights = (atoi(line + 6) != 0);
    } else if (strncmp(line, "HORN:", 5) == 0) {
        g_state.horn = (atoi(line + 5) != 0);
    } else if (strncmp(line, "BIN:", 4) == 0) {
        g_state.binary_telem = (atoi(line + 4) != 0);
    } else if (strcmp(line, "STATUS") == 0) {
        const TelemetrySnapshot s = g_state.snap;
        Serial.printf(
            "[STAT] mode=%s arm=%d fs=%d aeb=%d str=%+.1f thr=%+.0f L=%+.0f R=%+.0f dst=%ucm\n",
            s.sim_mode ? "SIM" : "SER", s.armed, s.failsafe, s.aeb_active,
            s.steering_deg, s.throttle_pct, s.left_pct, s.right_pct, s.distance_cm
        );
    } else {
        Serial.printf("[ERR] Unknown cmd: %s (type HELP)\n", line);
    }

    xSemaphoreGive(g_state_mtx);
}

void handleBinaryFrame(uint8_t type, uint8_t len, const uint8_t *payload) {
    if (xSemaphoreTake(g_state_mtx, pdMS_TO_TICKS(20)) != pdTRUE) return;

    if (type == SL_PKT_CONTROL && len == sizeof(sl_control_payload_t)) {
        sl_control_payload_t pkt;
        memcpy(&pkt, payload, sizeof(pkt));
        g_state.sim_mode      = false;
        g_state.binary_telem  = true;
        g_state.cmd_steer_deg = static_cast<float>(pkt.steering_deg_x10) / 10.0f;
        g_state.cmd_throttle  = static_cast<float>(pkt.throttle_pct_x10) / 10.0f;
        g_state.serial_armed  = (pkt.flags & SL_FLAG_ARMED) != 0;
        g_state.headlights    = (pkt.flags & SL_FLAG_HEADLIGHTS) != 0;
        g_state.horn          = (pkt.flags & SL_FLAG_HORN) != 0;
        g_state.aeb_enabled   = (pkt.flags & SL_FLAG_AEB_ENABLE) != 0;
        g_state.estop         = (pkt.flags & SL_FLAG_ESTOP) != 0;
        g_state.last_cmd_ms   = millis();
    } else if (type == SL_PKT_HEARTBEAT) {
        g_state.last_cmd_ms = millis();
    } else if (type == SL_PKT_ESTOP) {
        g_state.estop = true;
        g_state.cmd_throttle = 0.0f;
        g_state.last_cmd_ms = millis();
    }

    xSemaphoreGive(g_state_mtx);
}

// ─── FreeRTOS Tasks ───────────────────────────────────────────────────────────
void taskComms(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        while (Serial.available() > 0) {
            const uint8_t b = static_cast<uint8_t>(Serial.read());

            // 1) Try binary SteerLink protocol parser
            if (sl_parser_feed(&g_parser, b)) {
                handleBinaryFrame(g_parser.type, g_parser.len, g_parser.payload);
                g_cli_len = 0;
                continue;
            }

            // 2) Parallel human-readable CLI parser (ignored inside binary frames)
            if (g_parser.state == 0) {
                if (b == '\r' || b == '\n') {
                    if (g_cli_len > 0) {
                        g_cli_buf[g_cli_len] = '\0';
                        handleCliLine(g_cli_buf);
                        g_cli_len = 0;
                    }
                } else if (b >= 32 && b < 127 && g_cli_len < sizeof(g_cli_buf) - 1) {
                    g_cli_buf[g_cli_len++] = static_cast<char>(b);
                }
            }
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(sl_cfg::PERIOD_COMMS_MS));
    }
}

void taskUltrasonic(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        const uint16_t cm = g_ultrasonic.readCm();
        if (xSemaphoreTake(g_state_mtx, pdMS_TO_TICKS(10)) == pdTRUE) {
            g_state.distance_cm = cm;
            xSemaphoreGive(g_state_mtx);
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(sl_cfg::PERIOD_ULTRASONIC_MS));
    }
}

void taskControl(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();
    const float dt_s = static_cast<float>(sl_cfg::PERIOD_CONTROL_MS) / 1000.0f;
    bool prev_btn = HIGH;
    uint32_t hb_counter = 0;

    for (;;) {
        const bool btn_now = digitalRead(sl_cfg::PIN_JOY_BTN);
        const bool btn_pressed = (prev_btn == HIGH && btn_now == LOW);
        prev_btn = btn_now;

        const bool hw_armed = (digitalRead(sl_cfg::PIN_ARM_SWITCH) == LOW);

        bool     sim_mode, aeb_en, ser_armed, headlights, horn, estop;
        float    req_steer, req_throttle;
        uint32_t last_cmd_ms;
        uint16_t dist_cm;

        xSemaphoreTake(g_state_mtx, portMAX_DELAY);
        if (btn_pressed) {
            g_state.sim_mode = !g_state.sim_mode;
            g_state.estop = false;
            g_state.last_cmd_ms = millis();
        }
        sim_mode     = g_state.sim_mode;
        aeb_en       = g_state.aeb_enabled;
        ser_armed    = g_state.serial_armed;
        headlights   = g_state.headlights;
        horn         = g_state.horn;
        estop        = g_state.estop;
        req_steer    = g_state.cmd_steer_deg;
        req_throttle = g_state.cmd_throttle;
        last_cmd_ms  = g_state.last_cmd_ms;
        dist_cm      = g_state.distance_cm;
        xSemaphoreGive(g_state_mtx);

        // Read Wokwi / bench joystick in SIM mode
        if (sim_mode) {
            const float jx = mapAdcSigned(analogRead(sl_cfg::PIN_JOY_HORZ));
            const float jy = mapAdcSigned(analogRead(sl_cfg::PIN_JOY_VERT));
            req_steer    = jx * sl_cfg::STEER_MAX_DEG;
            req_throttle = jy * 100.0f;
        }

        const uint32_t now_ms = millis();
        const bool failsafe = (!sim_mode) && ((now_ms - last_cmd_ms) > sl_cfg::FAILSAFE_MS);
        const bool armed = hw_armed && ser_armed && !estop;

        // Auto Emergency Braking (only blocks forward motion)
        const bool aeb_stop = aeb_en && (dist_cm <= sl_cfg::AEB_STOP_CM) && (req_throttle > 0.0f);
        const bool aeb_warn = aeb_en && (dist_cm <= sl_cfg::AEB_WARN_CM) && (dist_cm > sl_cfg::AEB_STOP_CM);

        float final_throttle = req_throttle;
        bool  brake_active   = false;

        if (!armed || failsafe) {
            final_throttle = 0.0f;
            brake_active   = estop || failsafe;
            if (failsafe) req_steer = 0.0f;
        } else if (aeb_stop) {
            final_throttle = 0.0f;
            brake_active   = true;
        } else if (aeb_warn && final_throttle > 40.0f) {
            final_throttle = 40.0f;  // Speed cap in warning zone
        }

        g_steering.setTargetDeg(req_steer);
        g_steering.update(dt_s);

        g_motors.setCommand(final_throttle, g_steering.currentDeg(), brake_active);
        g_motors.update(dt_s);

        // Indicators & buzzer
        const bool brake_led = brake_active || g_motors.isBraking() || g_motors.isReversing();
        digitalWrite(sl_cfg::PIN_LED_BRAKE, brake_led ? HIGH : LOW);
        digitalWrite(sl_cfg::PIN_LED_HEAD, headlights ? HIGH : LOW);

        const bool beep_warn = aeb_warn && ((hb_counter / 10u) % 2u == 0u);
        digitalWrite(sl_cfg::PIN_BUZZER, (horn || aeb_stop || beep_warn) ? HIGH : LOW);

        // Status LED heartbeat (fast when failsafe/AEB, steady when armed, slow when safe)
        const uint32_t blink_div = (failsafe || aeb_stop) ? 5u : (armed ? 25u : 50u);
        digitalWrite(sl_cfg::PIN_LED_STATUS, ((hb_counter / blink_div) % 2u == 0u) ? HIGH : LOW);
        ++hb_counter;

        xSemaphoreTake(g_state_mtx, portMAX_DELAY);
        g_state.snap.steering_deg = g_steering.currentDeg();
        g_state.snap.throttle_pct = g_motors.appliedThrottle();
        g_state.snap.left_pct     = g_motors.leftPct();
        g_state.snap.right_pct    = g_motors.rightPct();
        g_state.snap.distance_cm  = dist_cm;
        g_state.snap.uptime_s     = now_ms / 1000u;
        g_state.snap.sim_mode     = sim_mode;
        g_state.snap.armed        = armed;
        g_state.snap.failsafe     = failsafe;
        g_state.snap.aeb_active   = aeb_stop;
        g_state.snap.aeb_warn     = aeb_warn;
        g_state.snap.headlights   = headlights;
        xSemaphoreGive(g_state_mtx);

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(sl_cfg::PERIOD_CONTROL_MS));
    }
}

void taskTelemetry(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();

    for (;;) {
        TelemetrySnapshot s;
        bool bin_mode = false;
        uint8_t seq = 0;

        xSemaphoreTake(g_state_mtx, portMAX_DELAY);
        s = g_state.snap;
        bin_mode = g_state.binary_telem;
        seq = g_state.tx_seq++;
        xSemaphoreGive(g_state_mtx);

        g_oled.render(s);

        if (bin_mode) {
            sl_telemetry_payload_t t = {};
            t.steering_deg_x10 = static_cast<int16_t>(roundf(s.steering_deg * 10.0f));
            t.throttle_pct_x10 = static_cast<int16_t>(roundf(s.throttle_pct * 10.0f));
            t.distance_cm      = s.distance_cm;
            t.uptime_s         = static_cast<uint16_t>(s.uptime_s & 0xFFFFu);
            t.state_flags      = (s.armed ? SL_STATE_ARMED : 0u) |
                                 (s.failsafe ? SL_STATE_FAILSAFE : 0u) |
                                 (s.aeb_active ? SL_STATE_AEB_ACTIVE : 0u) |
                                 (s.sim_mode ? SL_STATE_SIM_MODE : 0u) |
                                 (s.throttle_pct < -1.0f ? SL_STATE_REVERSING : 0u);
            t.link_rssi        = s.failsafe ? 0u : 100u;

            uint8_t frame[SL_MAX_FRAME_SIZE];
            const size_t n = sl_encode_frame(SL_PKT_TELEMETRY, seq, &t, sizeof(t), frame, sizeof(frame));
            if (n > 0) {
                Serial.write(frame, n);
            }
        } else {
            Serial.printf(
                "SL5 | %s | %-4s | STR:%+5.1f | THR:%+4.0f%% | L:%+4.0f R:%+4.0f | DST:%3ucm%s\n",
                s.sim_mode ? "SIM" : "SER",
                s.aeb_active ? "AEB!" : (s.failsafe ? "FS!" : (s.armed ? "ARM" : "SAFE")),
                s.steering_deg,
                s.throttle_pct,
                s.left_pct,
                s.right_pct,
                s.distance_cm,
                s.aeb_warn ? " [WARN]" : ""
            );
        }

        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(sl_cfg::PERIOD_TELEMETRY_MS));
    }
}

}  // namespace

void setup() {
    Serial.begin(sl_cfg::SERIAL_BAUD);
    delay(100);

    pinMode(sl_cfg::PIN_JOY_BTN, INPUT_PULLUP);
    pinMode(sl_cfg::PIN_ARM_SWITCH, INPUT_PULLUP);
    pinMode(sl_cfg::PIN_LED_STATUS, OUTPUT);
    pinMode(sl_cfg::PIN_LED_BRAKE, OUTPUT);
    pinMode(sl_cfg::PIN_LED_HEAD, OUTPUT);
    pinMode(sl_cfg::PIN_BUZZER, OUTPUT);

    analogReadResolution(12);
    sl_parser_reset(&g_parser);

    g_state_mtx = xSemaphoreCreateMutex();
    g_steering.begin();
    g_motors.begin();
    g_ultrasonic.begin();
    const bool oled_ok = g_oled.begin();

    Serial.println();
    Serial.println(F("=========================================="));
    Serial.println(F("  SteerLink V5 Vehicle Controller Ready!  "));
    Serial.printf("  OLED: %s | Mode: SIM (Joystick)\n", oled_ok ? "OK" : "NOT FOUND");
    Serial.println(F("  Type HELP for Serial CLI commands.      "));
    Serial.println(F("=========================================="));

    // Pin comms/telemetry to Core 0, real-time control/ultrasonic to Core 1
    xTaskCreatePinnedToCore(taskComms,      "comms",      4096, nullptr, 3, nullptr, 0);
    xTaskCreatePinnedToCore(taskTelemetry,  "telemetry",  4096, nullptr, 1, nullptr, 0);
    xTaskCreatePinnedToCore(taskUltrasonic, "ultrasonic", 3072, nullptr, 2, nullptr, 1);
    xTaskCreatePinnedToCore(taskControl,    "control",    4096, nullptr, 4, nullptr, 1);
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}
