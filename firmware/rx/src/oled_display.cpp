#include "oled_display.h"
#include "config.h"
#include <Wire.h>
#include <stdio.h>
#include <string.h>

namespace {

// Minimal 5x7 ASCII font (0x20 ' ' .. 0x5A 'Z', lowercase mapped to uppercase)
static const uint8_t kFont5x7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // ' '
    {0x00,0x00,0x5F,0x00,0x00}, // '!'
    {0x00,0x07,0x00,0x07,0x00}, // '"'
    {0x14,0x7F,0x14,0x7F,0x14}, // '#'
    {0x24,0x2A,0x7F,0x2A,0x12}, // '$'
    {0x23,0x13,0x08,0x64,0x62}, // '%'
    {0x36,0x49,0x55,0x22,0x50}, // '&'
    {0x00,0x05,0x03,0x00,0x00}, // '''
    {0x00,0x1C,0x22,0x41,0x00}, // '('
    {0x00,0x41,0x22,0x1C,0x00}, // ')'
    {0x14,0x08,0x3E,0x08,0x14}, // '*'
    {0x08,0x08,0x3E,0x08,0x08}, // '+'
    {0x00,0x50,0x30,0x00,0x00}, // ','
    {0x08,0x08,0x08,0x08,0x08}, // '-'
    {0x00,0x60,0x60,0x00,0x00}, // '.'
    {0x20,0x10,0x08,0x04,0x02}, // '/'
    {0x3E,0x51,0x49,0x45,0x3E}, // '0'
    {0x00,0x42,0x7F,0x40,0x00}, // '1'
    {0x42,0x61,0x51,0x49,0x46}, // '2'
    {0x21,0x41,0x45,0x4B,0x31}, // '3'
    {0x18,0x14,0x12,0x7F,0x10}, // '4'
    {0x27,0x45,0x45,0x45,0x39}, // '5'
    {0x3C,0x4A,0x49,0x49,0x30}, // '6'
    {0x01,0x71,0x09,0x05,0x03}, // '7'
    {0x36,0x49,0x49,0x49,0x36}, // '8'
    {0x06,0x49,0x49,0x29,0x1E}, // '9'
    {0x00,0x36,0x36,0x00,0x00}, // ':'
    {0x00,0x56,0x36,0x00,0x00}, // ';'
    {0x08,0x14,0x22,0x41,0x00}, // '<'
    {0x14,0x14,0x14,0x14,0x14}, // '='
    {0x00,0x41,0x22,0x14,0x08}, // '>'
    {0x02,0x01,0x51,0x09,0x06}, // '?'
    {0x32,0x49,0x79,0x41,0x3E}, // '@'
    {0x7E,0x11,0x11,0x11,0x7E}, // 'A'
    {0x7F,0x49,0x49,0x49,0x36}, // 'B'
    {0x3E,0x41,0x41,0x41,0x22}, // 'C'
    {0x7F,0x41,0x41,0x22,0x1C}, // 'D'
    {0x7F,0x49,0x49,0x49,0x41}, // 'E'
    {0x7F,0x09,0x09,0x09,0x01}, // 'F'
    {0x3E,0x41,0x49,0x49,0x7A}, // 'G'
    {0x7F,0x08,0x08,0x08,0x7F}, // 'H'
    {0x00,0x41,0x7F,0x41,0x00}, // 'I'
    {0x20,0x40,0x41,0x3F,0x01}, // 'J'
    {0x7F,0x08,0x14,0x22,0x41}, // 'K'
    {0x7F,0x40,0x40,0x40,0x40}, // 'L'
    {0x7F,0x02,0x0C,0x02,0x7F}, // 'M'
    {0x7F,0x04,0x08,0x10,0x7F}, // 'N'
    {0x3E,0x41,0x41,0x41,0x3E}, // 'O'
    {0x7F,0x09,0x09,0x09,0x06}, // 'P'
    {0x3E,0x41,0x51,0x21,0x5E}, // 'Q'
    {0x7F,0x09,0x19,0x29,0x46}, // 'R'
    {0x46,0x49,0x49,0x49,0x31}, // 'S'
    {0x01,0x01,0x7F,0x01,0x01}, // 'T'
    {0x3F,0x40,0x40,0x40,0x3F}, // 'U'
    {0x1F,0x20,0x40,0x20,0x1F}, // 'V'
    {0x3F,0x40,0x38,0x40,0x3F}, // 'W'
    {0x63,0x14,0x08,0x14,0x63}, // 'X'
    {0x07,0x08,0x70,0x08,0x07}, // 'Y'
    {0x61,0x51,0x49,0x45,0x43}  // 'Z'
};

}  // namespace

void OledDisplay::sendCmd(uint8_t cmd) {
    Wire.beginTransmission(sl_cfg::OLED_I2C_ADDR);
    Wire.write(0x00);
    Wire.write(cmd);
    Wire.endTransmission();
}

bool OledDisplay::begin() {
    Wire.begin(sl_cfg::PIN_I2C_SDA, sl_cfg::PIN_I2C_SCL);
    Wire.setClock(400000);

    Wire.beginTransmission(sl_cfg::OLED_I2C_ADDR);
    if (Wire.endTransmission() != 0) {
        available_ = false;
        return false;
    }

    static const uint8_t init_seq[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,
        0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x12,
        0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6, 0xAF
    };
    for (uint8_t c : init_seq) {
        sendCmd(c);
    }

    clear();
    flush();
    available_ = true;
    return true;
}

void OledDisplay::clear() {
    memset(fb_, 0, sizeof(fb_));
}

void OledDisplay::setPixel(int x, int y, bool on) {
    if (x < 0 || x >= 128 || y < 0 || y >= 64) return;
    uint8_t &cell = fb_[x + (y / 8) * 128];
    const uint8_t mask = static_cast<uint8_t>(1u << (y & 7));
    if (on) cell |= mask;
    else    cell &= static_cast<uint8_t>(~mask);
}

void OledDisplay::drawChar(int x, int y, char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 32);
    if (c < ' ' || c > 'Z') c = ' ';
    const uint8_t *glyph = kFont5x7[c - ' '];
    for (int col = 0; col < 5; ++col) {
        uint8_t bits = glyph[col];
        for (int row = 0; row < 7; ++row) {
            if (bits & (1u << row)) {
                setPixel(x + col, y + row, true);
            }
        }
    }
}

void OledDisplay::drawText(int x, int y, const char *s) {
    int cx = x;
    while (*s && cx < 123) {
        drawChar(cx, y, *s++);
        cx += 6;
    }
}

void OledDisplay::drawRect(int x, int y, int w, int h) {
    for (int i = 0; i < w; ++i) {
        setPixel(x + i, y, true);
        setPixel(x + i, y + h - 1, true);
    }
    for (int j = 0; j < h; ++j) {
        setPixel(x, y + j, true);
        setPixel(x + w - 1, y + j, true);
    }
}

void OledDisplay::drawBar(int x, int y, int w, int h, float norm_signed) {
    drawRect(x, y, w, h);
    const int mid = x + w / 2;
    for (int j = 1; j < h - 1; ++j) {
        setPixel(mid, y + j, true);
    }
    const float clamped = constrain(norm_signed, -1.0f, 1.0f);
    const int half = (w / 2) - 2;
    const int fill = static_cast<int>(roundf(fabsf(clamped) * half));
    if (fill <= 0) return;

    const int x0 = (clamped >= 0.0f) ? (mid + 1) : (mid - fill);
    const int x1 = (clamped >= 0.0f) ? (mid + fill) : (mid - 1);
    for (int px = x0; px <= x1; ++px) {
        for (int py = y + 2; py < y + h - 2; ++py) {
            setPixel(px, py, true);
        }
    }
}

void OledDisplay::flush() {
    sendCmd(0x21); sendCmd(0); sendCmd(127);
    sendCmd(0x22); sendCmd(0); sendCmd(7);

    // Send in 16-byte chunks to stay within Wire buffer
    for (size_t i = 0; i < sizeof(fb_); i += 16) {
        Wire.beginTransmission(sl_cfg::OLED_I2C_ADDR);
        Wire.write(0x40);
        Wire.write(&fb_[i], 16);
        Wire.endTransmission();
    }
}

void OledDisplay::render(const TelemetrySnapshot &t) {
    if (!available_) return;
    clear();

    char line[24];
    const char *mode_str = t.sim_mode ? "SIM" : "SER";
    const char *state_str = t.aeb_active ? "AEB!" :
                            t.failsafe   ? "FS!"  :
                            t.armed      ? "ARM"  : "SAFE";
    snprintf(line, sizeof(line), "SL V5 [%s] %s", mode_str, state_str);
    drawText(0, 0, line);
    for (int x = 0; x < 128; ++x) setPixel(x, 9, true);

    snprintf(line, sizeof(line), "STR:%+5.1f", t.steering_deg);
    drawText(0, 14, line);
    drawBar(62, 13, 64, 9, t.steering_deg / sl_cfg::STEER_MAX_DEG);

    snprintf(line, sizeof(line), "THR:%+5.0f%%", t.throttle_pct);
    drawText(0, 27, line);
    drawBar(62, 26, 64, 9, t.throttle_pct / 100.0f);

    snprintf(line, sizeof(line), "L:%+4.0f R:%+4.0f", t.left_pct, t.right_pct);
    drawText(0, 40, line);

    const char *aeb_tag = t.aeb_active ? "STOP" : (t.aeb_warn ? "WARN" : "OK");
    snprintf(line, sizeof(line), "DST:%3uCM %s", static_cast<unsigned>(t.distance_cm), aeb_tag);
    drawText(0, 54, line);

    flush();
}
