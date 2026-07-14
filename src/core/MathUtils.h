#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <math.h>
#include <Arduino.h>

namespace FOC {

// ============ 数学常量 ============
// 使用 FOC_ 前缀完全避免与任何系统库冲突
constexpr float FOC_PI = 3.14159265359f;
constexpr float FOC_TWO_PI = 6.28318530718f;
constexpr float FOC_PI_2 = 1.57079632679f;
constexpr float FOC_PI_3 = 1.0471975512f;
constexpr float FOC_SQRT3 = 1.73205080757f;
constexpr float FOC_SQRT3_2 = 0.86602540378f;
constexpr float FOC_INV_SQRT3 = 0.57735026919f;
constexpr float FOC_TWO_SQRT3 = 1.15470053838f;

// ============ 工具函数 ============

/**
 * @brief 归一化角度到 [0, 2π)
 */
inline float normalizeAngle(float angle) {
    float a = fmodf(angle, FOC_TWO_PI);
    if (a < 0) {
        a += FOC_TWO_PI;
    }
    return a;
}

/**
 * @brief 约束函数 - 避免与 Arduino 的 constrain 宏冲突
 */
inline float clip(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

/**
 * @brief 浮点绝对值
 */
inline float absFloat(float value) {
    return value < 0 ? -value : value;
}

/**
 * @brief 死区函数
 */
inline float deadband(float value, float threshold) {
    return absFloat(value) < threshold ? 0 : value;
}

/**
 * @brief 角度差计算
 */
inline float angleDiff(float angle_a, float angle_b) {
    float diff = angle_a - angle_b;
    if (diff > FOC_PI) diff -= FOC_TWO_PI;
    if (diff < -FOC_PI) diff += FOC_TWO_PI;
    return diff;
}

} // namespace FOC

#endif