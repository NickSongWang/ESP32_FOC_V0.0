#include "ESP32PWM.h"
#include "core/MathUtils.h"

// ESP32 LEDC库
#include <esp32-hal-ledc.h>

namespace FOC {

// ========== 构造函数 ==========
ESP32PWM::ESP32PWM(uint8_t pinA, uint8_t pinB, uint8_t pinC) {
    _pins[0] = pinA;
    _pins[1] = pinB;
    _pins[2] = pinC;

    _current_duty[0] = 0;
    _current_duty[1] = 0;
    _current_duty[2] = 0;

    _freq = 0;
    _resolution = 0;
    _max_duty = 0;
    _initialized = false;
}

// ========== 初始化 ==========
void ESP32PWM::init(uint32_t freq, uint8_t resolution) {
    _freq = freq;
    _resolution = resolution;
    _max_duty = (1 << resolution) - 1;

    // 检查 ESP32 Arduino Core 版本，使用不同的 API
    #if defined(ESP_ARDUINO_VERSION) && ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        // ----- 新版本 (3.0.0+) -----
        // 使用 ledcAttach，它会自动分配通道
        for (int i = 0; i < 3; i++) {
            if (!ledcAttach(_pins[i], freq, resolution)) {
                // 可选的错误处理：如果配置失败，打印错误或采取其他行动
                // Serial.printf("PWM 引脚 %d 配置失败！\n", _pins[i]);
            }
            // 初始输出 0
            ledcWrite(_pins[i], 0);
        }
    #else
        // ----- 旧版本 (2.x) -----
        // 使用旧版 ledcSetup 和 ledcAttachPin
        for (int i = 0; i < 3; i++) {
            ledcSetup(i, freq, resolution);
            ledcAttachPin(_pins[i], i);
            ledcWrite(i, 0);
        }
    #endif

    _initialized = true;
}

// ========== 设置单个通道占空比 ==========
void ESP32PWM::setDuty(uint8_t channel, float duty) {
    if (!_initialized || channel > 2) return;

    duty = clip(duty, 0.0f, 1.0f);
    _current_duty[channel] = duty;

    uint32_t duty_value = (uint32_t)(duty * _max_duty);

    #if defined(ESP_ARDUINO_VERSION) && ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        // 新版本：ledcWrite 直接使用引脚
        ledcWrite(_pins[channel], duty_value);
    #else
        // 旧版本：ledcWrite 使用通道号
        ledcWrite(channel, duty_value);
    #endif
}

// ========== 设置三相占空比 ==========
void ESP32PWM::setDuty3(float da, float db, float dc) {
    if (!_initialized) return;

    da = clip(da, 0.0f, 1.0f);
    db = clip(db, 0.0f, 1.0f);
    dc = clip(dc, 0.0f, 1.0f);

    _current_duty[0] = da;
    _current_duty[1] = db;
    _current_duty[2] = dc;

    uint32_t duty_a = (uint32_t)(da * _max_duty);
    uint32_t duty_b = (uint32_t)(db * _max_duty);
    uint32_t duty_c = (uint32_t)(dc * _max_duty);

    #if defined(ESP_ARDUINO_VERSION) && ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
        // 新版本：直接使用引脚
        ledcWrite(_pins[0], duty_a);
        ledcWrite(_pins[1], duty_b);
        ledcWrite(_pins[2], duty_c);
    #else
        // 旧版本：使用通道号 (0, 1, 2)
        ledcWrite(0, duty_a);
        ledcWrite(1, duty_b);
        ledcWrite(2, duty_c);
    #endif
}

// ========== 禁用PWM ==========
void ESP32PWM::disable() {
    if (!_initialized) return;

    // 保存当前值并输出 0
    for (int i = 0; i < 3; i++) {
        #if defined(ESP_ARDUINO_VERSION) && ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
            ledcWrite(_pins[i], 0);
        #else
            ledcWrite(i, 0);
        #endif
    }
}

// ========== 启用PWM ==========
void ESP32PWM::enable() {
    if (!_initialized) return;

    // 恢复之前的值
    for (int i = 0; i < 3; i++) {
        uint32_t duty_value = (uint32_t)(_current_duty[i] * _max_duty);
        #if defined(ESP_ARDUINO_VERSION) && ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0)
            ledcWrite(_pins[i], duty_value);
        #else
            ledcWrite(i, duty_value);
        #endif
    }
}

} // namespace FOC