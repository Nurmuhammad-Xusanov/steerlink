#pragma once

#include <Arduino.h>

/**
 * @file config.h
 * @brief Hardware pinout, limits, and timing constants for SteerLink V5 (ESP32).
 *
 * Matches SteerLink V5 FreeCAD assembly:
 *   - MCU:          ESP32 DevKit 30-pin (board-esp32-devkit-c-v4 in Wokwi)
 *   - Steering:     SG90 micro servo (Ackermann drag-link + tie-rod)
 *   - Propulsion:   L298N dual H-bridge + 2x rear TT geared DC motors
 *   - Safety (AEB): HC-SR04 front ultrasonic distance sensor
 *   - Telemetry:    SSD1306 128x64 I2C OLED
 *   - Controls:     Analog joystick (Wokwi sim / bench test) + KCD1 arm switch
 */

namespace sl_cfg {

// ─── Pin Map (ADC1-safe, no boot-strapping conflicts) ─────────────────────────
constexpr uint8_t PIN_SERVO_STEER  = 13;

// L298N Motor A (Rear Left TT Motor)
constexpr uint8_t PIN_MOTOR_L_EN   = 25;
constexpr uint8_t PIN_MOTOR_L_IN1  = 26;
constexpr uint8_t PIN_MOTOR_L_IN2  = 27;

// L298N Motor B (Rear Right TT Motor)
constexpr uint8_t PIN_MOTOR_R_EN   = 32;
constexpr uint8_t PIN_MOTOR_R_IN3  = 14;
constexpr uint8_t PIN_MOTOR_R_IN4  = 33;

// HC-SR04 Ultrasonic Sensor (AEB)
constexpr uint8_t PIN_US_TRIG      = 5;
constexpr uint8_t PIN_US_ECHO      = 18;

// Wokwi / Bench Analog Joystick (ADC1 channels - safe with Wi-Fi)
constexpr uint8_t PIN_JOY_HORZ     = 34;  // Steering (-30..+30 deg)
constexpr uint8_t PIN_JOY_VERT     = 35;  // Throttle (-100..+100 %)
constexpr uint8_t PIN_JOY_BTN      = 19;  // Push button: toggle SIM / SERIAL

// Arm / Safety slide switch (KCD1-101)
constexpr uint8_t PIN_ARM_SWITCH   = 23;  // LOW = ARMED, HIGH = DISARMED

// SSD1306 OLED (I2C)
constexpr uint8_t PIN_I2C_SDA      = 21;
constexpr uint8_t PIN_I2C_SCL      = 22;
constexpr uint8_t OLED_I2C_ADDR    = 0x3C;

// Status LEDs & Buzzer
constexpr uint8_t PIN_LED_STATUS   = 2;   // Onboard blue LED
constexpr uint8_t PIN_LED_BRAKE    = 4;   // Red brake / reverse / AEB LED
constexpr uint8_t PIN_LED_HEAD     = 16;  // Headlights
constexpr uint8_t PIN_BUZZER       = 17;  // Horn / AEB warning buzzer

// ─── PWM Parameters ───────────────────────────────────────────────────────────
constexpr uint32_t SERVO_PWM_FREQ  = 50;      // Hz (standard SG90)
constexpr uint8_t  SERVO_PWM_BITS  = 14;      // 16384 ticks / 20ms (~1.22 us/tick)
constexpr uint8_t  SERVO_LEDC_CH   = 0;

constexpr uint32_t MOTOR_PWM_FREQ  = 1000;    // Hz (L298N clean audible/Wokwi PWM)
constexpr uint8_t  MOTOR_PWM_BITS  = 10;      // 0..1023 duty
constexpr uint8_t  MOTOR_L_LEDC_CH = 1;
constexpr uint8_t  MOTOR_R_LEDC_CH = 2;

// ─── Mechanical / Steering Calibration (SteerLink V5 Ackermann) ───────────────
constexpr float STEER_MAX_DEG      = 30.0f;   // Physical CAD sweep limit (+/-30 deg)
constexpr float SERVO_CENTER_US    = 1500.0f; // Center pulse width (us)
constexpr float SERVO_US_PER_DEG   = 11.11f;  // ~500us / 45 deg
constexpr float SERVO_TRIM_DEG     = 0.0f;    // Fine alignment trim
constexpr float STEER_SLEW_DPS     = 180.0f;  // Max steering slew rate (deg/s)

// ─── Motor & Throttle Tuning ──────────────────────────────────────────────────
constexpr float THROTTLE_DEADZONE  = 4.0f;    // % below which motors stop
constexpr float MOTOR_MAX_SLEW     = 220.0f;  // %/s acceleration limit
constexpr float DIFF_TURN_GAIN     = 0.25f;   // Mild electronic differential on turns
constexpr int   ADC_CENTER         = 2048;
constexpr int   ADC_DEADZONE       = 120;     // Counts around center

// ─── Safety: AEB & Failsafe ───────────────────────────────────────────────────
constexpr uint16_t AEB_WARN_CM     = 60;      // Beep + slow down threshold
constexpr uint16_t AEB_STOP_CM     = 25;      // Hard emergency stop threshold
constexpr uint32_t FAILSAFE_MS     = 500;     // Serial link timeout in SERIAL mode

// ─── Task Periods (ms) ────────────────────────────────────────────────────────
constexpr uint32_t PERIOD_CONTROL_MS    = 20;   // 50 Hz
constexpr uint32_t PERIOD_COMMS_MS      = 10;   // 100 Hz
constexpr uint32_t PERIOD_ULTRASONIC_MS = 100;  // 10 Hz
constexpr uint32_t PERIOD_TELEMETRY_MS  = 250;  // 4 Hz

// ─── Serial ───────────────────────────────────────────────────────────────────
constexpr uint32_t SERIAL_BAUD = 115200;

// ─── LEDC v2 / v3 Compatibility Helpers ───────────────────────────────────────
inline void sl_ledc_attach(uint8_t pin, uint32_t freq, uint8_t bits, uint8_t ch) {
#if defined(ESP_ARDUINO_VERSION) && (ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0))
    (void)ch;
    ledcAttach(pin, freq, bits);
#else
    ledcSetup(ch, freq, bits);
    ledcAttachPin(pin, ch);
#endif
}

inline void sl_ledc_write(uint8_t pin, uint8_t ch, uint32_t duty) {
#if defined(ESP_ARDUINO_VERSION) && (ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0))
    (void)ch;
    ledcWrite(pin, duty);
#else
    (void)pin;
    ledcWrite(ch, duty);
#endif
}

}  // namespace sl_cfg
