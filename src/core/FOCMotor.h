#ifndef FOC_MOTOR_H
#define FOC_MOTOR_H

#include "drivers/PWM/ESP32PWM.h"
#include "FOCMath.h"
#include "PIDController.h"

namespace FOC {

/**
 * @brief FOC电机控制类
 * 提供电流环（扭矩控制）功能
 */
class FOCMotor {
public:
    /**
     * @brief 构造函数
     * @param pwm PWM驱动对象指针
     * @param pole_pairs 电机极对数
     */
    FOCMotor(ESP32PWM *pwm, uint8_t pole_pairs);

    /**
     * @brief 初始化电机
     * 设置PID参数，准备运行
     */
    void init();

    /**
     * @brief 设置目标扭矩 (q轴电流)
     * @param iq_target 目标iq电流 (A)
     */
    void setTorque(float iq_target);

    /**
     * @brief 更新电机状态
     * 应该在主循环中周期性调用
     * @param angle_el 当前电角度 (rad)
     * @param ia A相电流 (A)
     * @param ib B相电流 (A)
     */
    void update(float angle_el, float ia, float ib);

    // PID参数配置接口
    void setCurrentPID(float P, float I, float D, float limit, float ramp);

    /**
    * @brief 启用模拟测试模式
    * @param enable true: 启用模拟模式，不依赖真实传感器
    */
    void setSimulationMode(bool enable) {
        _simulation_mode = enable;
    }

    /**
    * @brief 获取当前计算出的三相电压 (用于调试输出)
    */
    void getOutputVoltages(float &va, float &vb, float &vc) {
        va = _va;
        vb = _vb;
        vc = _vc;
    }

private:
    ESP32PWM *_pwm;
    PIDController _pid_current;
    uint8_t _pole_pairs;
    float _iq_target;
    float _vd, _vq;
    float _va, _vb, _vc;
    bool _simulation_mode;
};

} // namespace FOC

#endif