#ifndef MY_ESP32_FOC_H
#define MY_ESP32_FOC_H

// ========== 核心算法 ==========
#include "core/MathUtils.h"
#include "core/PIDController.h"
#include "core/LowPassFilter.h"
#include "core/FOCMath.h"
#include "core/FOCMotor.h"      // ← 新增

// ========== 硬件驱动 ==========
#include "drivers/PWM/ESP32PWM.h"

// ========== 库版本信息 ==========
#define MY_ESP32_FOC_VERSION "0.1.0"

#endif