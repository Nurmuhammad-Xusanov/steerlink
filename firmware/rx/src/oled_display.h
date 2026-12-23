#pragma once

#include <Arduino.h>

struct TelemetrySnapshot {
    float    steering_deg;
    float    throttle_pct;
    float    left_pct;
    float    right_pct;
    uint16_t distance_cm;
    uint32_t uptime_s;
    bool     sim_mode;
    bool     armed;
    bool     failsafe;
    bool     aeb_active;
    bool     aeb_warn;
    bool     headlights;
};

/**
 * @brief Lightweight zero-dependency SSD1306 128x64 I2C telemetry display.
 */
class OledDisplay {
public:
    bool begin();
    void render(const TelemetrySnapshot &t);
    bool isAvailable() const { return available_; }

private:
    void sendCmd(uint8_t cmd);
    void flush();
    void clear();
    void setPixel(int x, int y, bool on);
    void drawChar(int x, int y, char c);
    void drawText(int x, int y, const char *s);
    void drawBar(int x, int y, int w, int h, float norm_signed);  // -1..+1
    void drawRect(int x, int y, int w, int h);

    bool    available_ = false;
    uint8_t fb_[128 * 8];
};
