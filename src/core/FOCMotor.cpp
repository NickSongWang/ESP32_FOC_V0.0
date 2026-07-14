#include "FOCMotor.h"

namespace FOC {

FOCMotor::FOCMotor(ESP32PWM *pwm, uint8_t pole_pairs)
    : _pwm(pwm), _pid_current(1.0f, 0.1f, 0.0f, 12.0f, 1000.0f),
      _pole_pairs(pole_pairs), _iq_target(0), _vd(0), _vq(0),
      _va(0), _vb(0), _vc(0) {}

void FOCMotor::init() {
    // 可以在这里做更多初始化
}

void FOCMotor::setTorque(float iq_target) {
    _iq_target = iq_target;
}

void FOCMotor::update(float angle_el, float ia, float ib) {
    // ========== 模拟模式 ==========
    // 如果启用了模拟模式，自动生成一个匀速旋转的角度和理想电流
    if (_simulation_mode) {
        static float sim_angle = 0.0f;
        sim_angle += 0.02f; // 每次更新增加角度
        if (sim_angle > FOC_TWO_PI) sim_angle -= FOC_TWO_PI;
        angle_el = sim_angle;

        // 生成理想的正弦电流 (模拟一个完美的电机)
        ia = 0.5f * sinf(angle_el);
        ib = 0.5f * sinf(angle_el - FOC_TWO_PI / 3.0f);
    }
    // ========== 模拟模式结束 ==========

    // 1. 电流采样 -> Clark变换 (使用可能被模拟模式修改过的 ia, ib)
    float i_alpha, i_beta;
    FOCMath::clark(ia, ib, 0, i_alpha, i_beta);

    // 2. Park变换 (得到实际的Id和Iq)
    float id_actual, iq_actual;
    FOCMath::park(i_alpha, i_beta, angle_el, id_actual, iq_actual);

    // 3. 电流环PID控制 (q轴)
    float iq_error = _iq_target - iq_actual;
    _vq = _pid_current.update(iq_error);

    // 4. d轴控制 (Id = 0)
    _vd = 0;

    // 5. 逆Park变换
    float v_alpha, v_beta;
    FOCMath::inversePark(_vd, _vq, angle_el, v_alpha, v_beta);

    // 6. 逆Clark变换 -> 三相电压
    FOCMath::inverseClark(v_alpha, v_beta, _va, _vb, _vc);

    // 7. SVPWM -> 占空比 -> 输出到PWM
    float da, db, dc;
    FOCMath::svpwm(_va, _vb, _vc, da, db, dc);
    _pwm->setDuty3(da, db, dc);
}

void FOCMotor::setCurrentPID(float P, float I, float D, float limit, float ramp) {
    _pid_current.setPID(P, I, D);
    _pid_current.setLimit(limit);
    _pid_current.setRamp(ramp);
}

} // namespace FOC