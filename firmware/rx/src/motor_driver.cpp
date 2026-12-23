#include "motor_driver.h"
#include "config.h"

namespace {
constexpr uint32_t kMaxDuty = (1u << sl_cfg::MOTOR_PWM_BITS) - 1u;
}  // namespace

void MotorDriver::begin() {
    pinMode(sl_cfg::PIN_MOTOR_L_IN1, OUTPUT);
    pinMode(sl_cfg::PIN_MOTOR_L_IN2, OUTPUT);
    pinMode(sl_cfg::PIN_MOTOR_R_IN3, OUTPUT);
    pinMode(sl_cfg::PIN_MOTOR_R_IN4, OUTPUT);

    sl_cfg::sl_ledc_attach(
        sl_cfg::PIN_MOTOR_L_EN,
        sl_cfg::MOTOR_PWM_FREQ,
        sl_cfg::MOTOR_PWM_BITS,
        sl_cfg::MOTOR_L_LEDC_CH
    );
    sl_cfg::sl_ledc_attach(
        sl_cfg::PIN_MOTOR_R_EN,
        sl_cfg::MOTOR_PWM_FREQ,
        sl_cfg::MOTOR_PWM_BITS,
        sl_cfg::MOTOR_R_LEDC_CH
    );

    stopImmediate();
}

void MotorDriver::setCommand(float throttle_pct, float steering_deg, bool brake) {
    target_throttle_ = constrain(throttle_pct, -100.0f, 100.0f);
    steering_deg_    = constrain(steering_deg, -sl_cfg::STEER_MAX_DEG, sl_cfg::STEER_MAX_DEG);
    brake_req_       = brake;
}

void MotorDriver::stopImmediate() {
    target_throttle_  = 0.0f;
    current_throttle_ = 0.0f;
    left_pct_         = 0.0f;
    right_pct_        = 0.0f;
    brake_req_        = false;
    braking_          = false;
    applyMotor(sl_cfg::PIN_MOTOR_L_EN, sl_cfg::MOTOR_L_LEDC_CH,
               sl_cfg::PIN_MOTOR_L_IN1, sl_cfg::PIN_MOTOR_L_IN2, 0.0f, false);
    applyMotor(sl_cfg::PIN_MOTOR_R_EN, sl_cfg::MOTOR_R_LEDC_CH,
               sl_cfg::PIN_MOTOR_R_IN3, sl_cfg::PIN_MOTOR_R_IN4, 0.0f, false);
}

void MotorDriver::update(float dt_s) {
    if (brake_req_) {
        target_throttle_  = 0.0f;
        current_throttle_ = 0.0f;
        left_pct_         = 0.0f;
        right_pct_        = 0.0f;
        braking_          = true;
        applyMotor(sl_cfg::PIN_MOTOR_L_EN, sl_cfg::MOTOR_L_LEDC_CH,
                   sl_cfg::PIN_MOTOR_L_IN1, sl_cfg::PIN_MOTOR_L_IN2, 0.0f, true);
        applyMotor(sl_cfg::PIN_MOTOR_R_EN, sl_cfg::MOTOR_R_LEDC_CH,
                   sl_cfg::PIN_MOTOR_R_IN3, sl_cfg::PIN_MOTOR_R_IN4, 0.0f, true);
        return;
    }

    const float max_step = sl_cfg::MOTOR_MAX_SLEW * max(dt_s, 0.001f);
    const float delta = target_throttle_ - current_throttle_;
    if (fabsf(delta) <= max_step) {
        current_throttle_ = target_throttle_;
    } else {
        current_throttle_ += (delta > 0.0f) ? max_step : -max_step;
    }

    braking_ = (fabsf(current_throttle_) > sl_cfg::THROTTLE_DEADZONE) &&
               (fabsf(target_throttle_) < fabsf(current_throttle_) - 5.0f);

    if (fabsf(current_throttle_) < sl_cfg::THROTTLE_DEADZONE) {
        left_pct_  = 0.0f;
        right_pct_ = 0.0f;
    } else {
        // Mild electronic differential: slow inner wheel slightly in turns
        const float steer_norm = steering_deg_ / sl_cfg::STEER_MAX_DEG;  // -1..+1
        const float diff = steer_norm * sl_cfg::DIFF_TURN_GAIN;
        const float l_scale = (diff > 0.0f) ? (1.0f - diff) : 1.0f;
        const float r_scale = (diff < 0.0f) ? (1.0f + diff) : 1.0f;
        left_pct_  = constrain(current_throttle_ * l_scale, -100.0f, 100.0f);
        right_pct_ = constrain(current_throttle_ * r_scale, -100.0f, 100.0f);
    }

    applyMotor(sl_cfg::PIN_MOTOR_L_EN, sl_cfg::MOTOR_L_LEDC_CH,
               sl_cfg::PIN_MOTOR_L_IN1, sl_cfg::PIN_MOTOR_L_IN2, left_pct_, false);
    applyMotor(sl_cfg::PIN_MOTOR_R_EN, sl_cfg::MOTOR_R_LEDC_CH,
               sl_cfg::PIN_MOTOR_R_IN3, sl_cfg::PIN_MOTOR_R_IN4, right_pct_, false);
}

void MotorDriver::applyMotor(
    uint8_t en_pin, uint8_t en_ch, uint8_t in1, uint8_t in2, float pct, bool brake
) {
    if (brake) {
        // Active short brake on L298N
        digitalWrite(in1, HIGH);
        digitalWrite(in2, HIGH);
        sl_cfg::sl_ledc_write(en_pin, en_ch, kMaxDuty);
        return;
    }

    const float mag = fabsf(pct);
    if (mag < sl_cfg::THROTTLE_DEADZONE) {
        digitalWrite(in1, LOW);
        digitalWrite(in2, LOW);
        sl_cfg::sl_ledc_write(en_pin, en_ch, 0);
        return;
    }

    if (pct > 0.0f) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
    }

    const uint32_t duty = static_cast<uint32_t>(roundf((constrain(mag, 0.0f, 100.0f) / 100.0f) * kMaxDuty));
    sl_cfg::sl_ledc_write(en_pin, en_ch, duty);
}
