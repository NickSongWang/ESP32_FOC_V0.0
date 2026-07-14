#ifndef LOW_PASS_FILTER_H
#define LOW_PASS_FILTER_H

#include <Arduino.h>

namespace FOC {

/**
 * @brief 一阶低通滤波器
 * 
 * 功能：
 * 1. 平滑信号，去除高频噪声
 * 2. 自动计算时间间隔
 * 3. 防止异常时间间隔导致输出突变
 * 
 * 使用示例：
 *   LowPassFilter filter(0.01);  // Tf = 10ms
 *   float filtered = filter.update(noisy_signal);
 */
class LowPassFilter {
public:
    /**
     * @brief 构造函数
     * @param Tf 时间常数 (秒)
     * 
     * Tf的选择：
     *   - Tf = 0.001 (1ms)   → 滤波很弱，响应很快
     *   - Tf = 0.01  (10ms)  → 适中，常用
     *   - Tf = 0.1   (100ms) → 滤波很强，响应很慢
     */
    LowPassFilter(float Tf = 0.01f);
    
    /**
     * @brief 更新滤波器
     * @param input 输入值
     * @return 滤波后的值
     * 
     * 注意：第一次调用时直接输出输入值
     */
    float update(float input);
    
    /**
     * @brief 重置滤波器状态
     */
    void reset();
    
    /**
     * @brief 设置时间常数
     */
    void setTimeConstant(float Tf);
    
    /**
     * @brief 获取当前滤波输出
     */
    float getOutput() const { return y_prev; }
    
    // 公开以便调试
    float Tf;  // 时间常数 (秒)
    
private:
    float y_prev;              // 上一次滤波输出
    unsigned long timestamp_prev; // 上一次更新时间
    bool initialized;          // 是否已初始化
};

} // namespace FOC

#endif