#include "ultrasonic.h"
#include "config.h"

namespace {
uint16_t median3(uint16_t a, uint16_t b, uint16_t c) {
    if (a > b) { uint16_t t = a; a = b; b = t; }
    if (b > c) { uint16_t t = b; b = c; c = t; }
    if (a > b) { uint16_t t = a; a = b; b = t; }
    return b;
}
}  // namespace

void UltrasonicSensor::begin() {
    pinMode(sl_cfg::PIN_US_TRIG, OUTPUT);
    pinMode(sl_cfg::PIN_US_ECHO, INPUT);
    digitalWrite(sl_cfg::PIN_US_TRIG, LOW);
}

uint16_t UltrasonicSensor::measureRawCm() {
    digitalWrite(sl_cfg::PIN_US_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(sl_cfg::PIN_US_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(sl_cfg::PIN_US_TRIG, LOW);

    // Timeout at 25 ms (~4.3 m max range)
    const unsigned long dur_us = pulseIn(sl_cfg::PIN_US_ECHO, HIGH, 25000UL);
    if (dur_us == 0) {
        return 0xFFFFu;
    }
    const uint32_t cm = dur_us / 58UL;
    return (cm > 400u) ? 400u : static_cast<uint16_t>(cm);
}

uint16_t UltrasonicSensor::readCm() {
    const uint16_t raw = measureRawCm();
    if (raw == 0xFFFFu) {
        return filtered_cm_;
    }
    samples_[sample_idx_] = raw;
    sample_idx_ = (sample_idx_ + 1u) % 3u;
    filtered_cm_ = median3(samples_[0], samples_[1], samples_[2]);
    return filtered_cm_;
}
