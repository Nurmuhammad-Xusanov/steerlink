#pragma once

#include <Arduino.h>

/**
 * @brief L298N dual H-bridge driver for 2x rear TT geared DC motors.
 */
class MotorDriver {
public:
    void begin();
    void setCommand(float throttle_pct, float steering_deg, bool brake);
    void stopImmediate();
    void update(float dt_s);

    float appliedThrottle() const { return current_throttle_; }
    float leftPct() const { return left_pct_; }
    float rightPct() const { return right_pct_; }
    bool  isBraking() const { return braking_; }
    bool  isReversing() const { return current_throttle_ < -1.0f; }

private:
    void applyMotor(uint8_t en_pin, uint8_t en_ch, uint8_t in1, uint8_t in2, float pct, bool brake);

    float target_throttle_  = 0.0f;
    float current_throttle_ = 0.0f;
    float steering_deg_     = 0.0f;
    float left_pct_         = 0.0f;
    float right_pct_        = 0.0f;
    bool  brake_req_        = false;
    bool  braking_          = false;
};
