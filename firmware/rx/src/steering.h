#pragma once

#include <Arduino.h>

/**
 * @brief SG90 Ackermann steering servo controller with slew-rate limiting.
 */
class SteeringController {
public:
    void begin();
    void setTargetDeg(float deg);
    void update(float dt_s);
    void centerImmediate();

    float currentDeg() const { return current_deg_; }
    float targetDeg() const { return target_deg_; }

private:
    void writePulseUs(float us);

    float target_deg_  = 0.0f;
    float current_deg_ = 0.0f;
};
