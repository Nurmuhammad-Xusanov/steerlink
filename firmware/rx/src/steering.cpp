#include "steering.h"
#include "config.h"

namespace {
constexpr float kMaxDeg = sl_cfg::STEER_MAX_DEG;
constexpr float kPeriodUs = 1000000.0f / static_cast<float>(sl_cfg::SERVO_PWM_FREQ);
constexpr uint32_t kMaxDuty = (1u << sl_cfg::SERVO_PWM_BITS) - 1u;
}  // namespace

void SteeringController::begin() {
    sl_cfg::sl_ledc_attach(
        sl_cfg::PIN_SERVO_STEER,
        sl_cfg::SERVO_PWM_FREQ,
        sl_cfg::SERVO_PWM_BITS,
        sl_cfg::SERVO_LEDC_CH
    );
    centerImmediate();
}

void SteeringController::setTargetDeg(float deg) {
    target_deg_ = constrain(deg, -kMaxDeg, kMaxDeg);
}

void SteeringController::centerImmediate() {
    target_deg_ = 0.0f;
    current_deg_ = 0.0f;
    writePulseUs(sl_cfg::SERVO_CENTER_US + sl_cfg::SERVO_TRIM_DEG * sl_cfg::SERVO_US_PER_DEG);
}

void SteeringController::update(float dt_s) {
    const float max_step = sl_cfg::STEER_SLEW_DPS * max(dt_s, 0.001f);
    const float delta = target_deg_ - current_deg_;
    if (fabsf(delta) <= max_step) {
        current_deg_ = target_deg_;
    } else {
        current_deg_ += (delta > 0.0f) ? max_step : -max_step;
    }

    const float angle_with_trim = current_deg_ + sl_cfg::SERVO_TRIM_DEG;
    const float pulse_us = constrain(
        sl_cfg::SERVO_CENTER_US + angle_with_trim * sl_cfg::SERVO_US_PER_DEG,
        550.0f,
        2450.0f
    );
    writePulseUs(pulse_us);
}

void SteeringController::writePulseUs(float us) {
    const uint32_t duty = static_cast<uint32_t>(roundf((us / kPeriodUs) * kMaxDuty));
    sl_cfg::sl_ledc_write(sl_cfg::PIN_SERVO_STEER, sl_cfg::SERVO_LEDC_CH, duty);
}
