#ifndef ESP32_PWM_H
#define ESP32_PWM_H

#include <Arduino.h>

namespace FOC {

/**
 * @brief ESP32 PWM驱动类
 * 
 * 功能：
 * 1. 控制3个PWM通道（A、B、C三相）
 * 2. 设置频率和分辨率
 * 3. 设置占空比 (0.0 ~ 1.0)
 * 4. 启用/禁用输出
 * 
 * 使用示例：
 *   ESP32PWM pwm(32, 33, 25);
 *   pwm.init(30000, 8);
 *   pwm.setDuty3(0.5, 0.3, 0.1);
 */
class ESP32PWM {
public:
    /**
     * @brief 构造函数
     * @param pinA A相PWM引脚
     * @param pinB B相PWM引脚
     * @param pinC C相PWM引脚
     */
    ESP32PWM(uint8_t pinA, uint8_t pinB, uint8_t pinC);
    
    /**
     * @brief 初始化PWM
     * @param freq PWM频率 (Hz)，推荐 20kHz-40kHz
     * @param resolution 分辨率 (位)，推荐 8-12位
     */
    void init(uint32_t freq = 30000, uint8_t resolution = 8);
    
    /**
     * @brief 设置单个通道占空比
     * @param channel 0=A, 1=B, 2=C
     * @param duty 占空比 (0.0 ~ 1.0)
     */
    void setDuty(uint8_t channel, float duty);
    
    /**
     * @brief 同时设置三相占空比
     * @param da A相占空比 (0.0 ~ 1.0)
     * @param db B相占空比 (0.0 ~ 1.0)
     * @param dc C相占空比 (0.0 ~ 1.0)
     */
    void setDuty3(float da, float db, float dc);
    
    /**
     * @brief 获取最大占空比数值
     */
    uint32_t getMaxDuty() const { return _max_duty; }
    
    /**
     * @brief 禁用所有PWM输出 (占空比=0)
     */
    void disable();
    
    /**
     * @brief 启用所有PWM输出 (恢复之前占空比)
     */
    void enable();
    
    /**
     * @brief 检查是否已初始化
     */
    bool isInitialized() const { return _initialized; }
    
private:
    uint8_t _pins[3];        // PWM引脚
    uint32_t _freq;          // PWM频率
    uint8_t _resolution;     // PWM分辨率
    uint32_t _max_duty;      // 最大占空比数值 (2^resolution - 1)
    float _current_duty[3];  // 当前占空比 (用于启用/禁用)
    bool _initialized;       // 是否已初始化
};

} // namespace FOC

#endif