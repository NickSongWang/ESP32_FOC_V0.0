#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#include <Arduino.h>

namespace FOC {

/**
 * @brief PID控制器类
 * 
 * 功能：
 * 1. 比例(P)、积分(I)、微分(D)控制
 * 2. 输出限幅（防止积分饱和）
 * 3. 输出变化率限制（防止突变）
 * 4. 自动计算时间间隔
 * 
 * 使用示例：
 *   PIDController pid(1.0, 0.1, 0.0, 10.0, 1000.0);
 *   float output = pid.update(error);
 */
class PIDController {
public:
    /**
     * @brief 构造函数
     * @param P 比例增益
     * @param I 积分增益
     * @param D 微分增益
     * @param limit 输出限幅 (绝对值，例如 limit=10 表示输出在 [-10, 10] 之间)
     * @param ramp 输出变化率限制 (单位：每秒最大变化量，0表示不限制)
     */
    PIDController(float P = 1.0f, 
                  float I = 0.0f, 
                  float D = 0.0f,
                  float limit = 100.0f, 
                  float ramp = 0.0f);
    
    /**
     * @brief 更新PID控制器
     * @param error 当前误差 (目标值 - 当前值)
     * @return 控制输出
     * 
     * 注意：第一次调用时不会产生有效输出，用于初始化
     */
    float update(float error);
    
    /**
     * @brief 重置PID状态
     * 清除积分累积和上次误差
     */
    void reset();
    
    /**
     * @brief 设置PID参数
     */
    void setPID(float P, float I, float D);
    void setLimit(float limit);
    void setRamp(float ramp);
    
    // PID参数（公开以便调试）
    float P;           // 比例增益
    float I;           // 积分增益
    float D;           // 微分增益
    float limit;       // 输出限幅
    float output_ramp; // 变化率限制
    
private:
    // 状态变量
    float error_prev;      // 上一次误差（用于微分和积分）
    float integral_prev;   // 积分累积值
    float output_prev;     // 上一次输出（用于变化率限制）
    unsigned long timestamp_prev; // 上一次更新时间
    bool initialized;      // 是否已初始化
};

} // namespace FOC

#endif