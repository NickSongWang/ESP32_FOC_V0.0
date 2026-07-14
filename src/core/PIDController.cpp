#include "PIDController.h"
#include "MathUtils.h"

namespace FOC {

PIDController::PIDController(float p, float i, float d, float lim, float ramp)
    : P(p), I(i), D(d), limit(lim), output_ramp(ramp),
      error_prev(0), integral_prev(0), output_prev(0),
      timestamp_prev(0), initialized(false) {}

float PIDController::update(float error) {
    unsigned long timestamp_now = micros();
    
    if (!initialized) {
        timestamp_prev = timestamp_now;
        error_prev = error;
        integral_prev = 0;
        output_prev = 0;
        initialized = true;
        return 0;
    }
    
    float dt = (timestamp_now - timestamp_prev) * 1e-6f;
    if (dt <= 0 || dt > 0.5f) {
        dt = 0.001f;
    }
    
    float proportional = P * error;
    float integral = integral_prev + I * dt * (error + error_prev) * 0.5f;
    integral = clip(integral, -limit, limit);
    float derivative = D * (error - error_prev) / dt;
    
    float output = proportional + integral + derivative;
    output = clip(output, -limit, limit);
    
    if (output_ramp > 0) {
        float rate = (output - output_prev) / dt;
        if (rate > output_ramp) {
            output = output_prev + output_ramp * dt;
        } else if (rate < -output_ramp) {
            output = output_prev - output_ramp * dt;
        }
    }
    
    error_prev = error;
    integral_prev = integral;
    output_prev = output;
    timestamp_prev = timestamp_now;
    
    return output;
}

void PIDController::reset() {
    initialized = false;
    error_prev = 0;
    integral_prev = 0;
    output_prev = 0;
    timestamp_prev = 0;
}

void PIDController::setPID(float p, float i, float d) {
    P = p;
    I = i;
    D = d;
}

void PIDController::setLimit(float lim) {
    limit = lim;
    integral_prev = clip(integral_prev, -limit, limit);
}

void PIDController::setRamp(float ramp) {
    output_ramp = ramp;
}

} // namespace FOC