#pragma once

#include <Arduino.h>

/**
 * @brief HC-SR04 front obstacle distance sensor with 3-sample median filter.
 */
class UltrasonicSensor {
public:
    void begin();
    uint16_t readCm();
    uint16_t lastCm() const { return filtered_cm_; }
    bool isValid() const { return filtered_cm_ != 0xFFFFu; }

private:
    uint16_t measureRawCm();

    uint16_t samples_[3]   = {400, 400, 400};
    uint8_t  sample_idx_   = 0;
    uint16_t filtered_cm_  = 400;
};
