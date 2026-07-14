#include "LowPassFilter.h"

namespace FOC {

// 构造函数
LowPassFilter::LowPassFilter(float tf) 
    : Tf(tf), y_prev(0), timestamp_prev(0), initialized(false) {
    // 所有初始化都在初始化列表中完成
}

// 更新滤波器
float LowPassFilter::update(float input) {
    // ========== 第1步：获取时间 ==========
    unsigned long timestamp_now = micros();
    
    // ========== 第2步：初始化检查 ==========
    // 第一次调用：直接输出输入值
    if (!initialized) {
        y_prev = input;
        timestamp_prev = timestamp_now;
        initialized = true;
        return input;
    }
    
    // ========== 第3步：计算时间差 ==========
    float dt = (timestamp_now - timestamp_prev) * 1e-6f;
    
    // ========== 第4步：防止异常值 ==========
    // 如果时间间隔为负（时间倒流？）或太长（>0.3秒）
    // 直接更新输出，不使用滤波
    if (dt < 0 || dt > 0.3f) {
        y_prev = input;
        timestamp_prev = timestamp_now;
        return input;
    }
    
    // ========== 第5步：一阶低通滤波 ==========
    // 公式：y = alpha * y_prev + (1-alpha) * input
    // 其中 alpha = Tf / (Tf + dt)
    float alpha = Tf / (Tf + dt);
    float y = alpha * y_prev + (1.0f - alpha) * input;
    
    // ========== 第6步：保存状态 ==========
    y_prev = y;
    timestamp_prev = timestamp_now;
    
    return y;
}

// 重置滤波器
void LowPassFilter::reset() {
    initialized = false;
    y_prev = 0;
    timestamp_prev = 0;
}

// 设置时间常数
void LowPassFilter::setTimeConstant(float tf) {
    Tf = tf;
}

} // namespace FOC