#ifndef FOC_MATH_H
#define FOC_MATH_H

#include "MathUtils.h"

namespace FOC {

/**
 * @brief FOC核心数学变换
 * 包含Clark变换、Park变换及其逆变换
 */
class FOCMath {
public:
    /**
     * @brief Clark变换：三相电流 -> 两相静止坐标系 (Ia, Ib, Ic -> Iα, Iβ)
     * @param ia A相电流
     * @param ib B相电流
     * @param ic C相电流（可选，如果为0则自动计算 ic = -ia - ib）
     * @param i_alpha 输出：α轴电流
     * @param i_beta  输出：β轴电流
     */
    static void clark(float ia, float ib, float ic, float &i_alpha, float &i_beta) {
        // 如果未提供C相电流，自动计算（平衡系统）
        if (ic == 0.0f) {
            ic = -ia - ib;
        }
        i_alpha = ia;
        i_beta = (ia + 2.0f * ib) * FOC_INV_SQRT3;
    }

    /**
     * @brief Park变换：两相静止 -> 两相旋转坐标系 (Iα, Iβ, θ -> Id, Iq)
     * @param i_alpha α轴电流
     * @param i_beta  β轴电流
     * @param theta   电角度 (rad)
     * @param id      输出：d轴电流 (励磁分量)
     * @param iq      输出：q轴电流 (扭矩分量)
     */
    static void park(float i_alpha, float i_beta, float theta, float &id, float &iq) {
        float cos_theta = cosf(theta);
        float sin_theta = sinf(theta);
        id = i_alpha * cos_theta + i_beta * sin_theta;
        iq = -i_alpha * sin_theta + i_beta * cos_theta;
    }

    /**
     * @brief 逆Park变换：两相旋转 -> 两相静止 (Vd, Vq, θ -> Vα, Vβ)
     */
    static void inversePark(float vd, float vq, float theta, float &v_alpha, float &v_beta) {
        float cos_theta = cosf(theta);
        float sin_theta = sinf(theta);
        v_alpha = vd * cos_theta - vq * sin_theta;
        v_beta = vd * sin_theta + vq * cos_theta;
    }

    /**
     * @brief 逆Clark变换：两相静止 -> 三相电压 (Vα, Vβ -> Va, Vb, Vc)
     */
    static void inverseClark(float v_alpha, float v_beta, float &va, float &vb, float &vc) {
        va = v_alpha;
        vb = -0.5f * v_alpha + FOC_SQRT3_2 * v_beta;
        vc = -0.5f * v_alpha - FOC_SQRT3_2 * v_beta;
    }

    /**
     * @brief SVPWM：空间矢量PWM调制 (Va, Vb, Vc -> 占空比 da, db, dc)
     * @param va, vb, vc 三相电压 (归一化到 -0.5~0.5 范围)
     * @param da, db, dc 输出占空比 (0.0 ~ 1.0)
     */
    static void svpwm(float va, float vb, float vc, float &da, float &db, float &dc) {
        // 将电压转换到占空比
        da = va + 0.5f;
        db = vb + 0.5f;
        dc = vc + 0.5f;

        // 限制占空比到 [0, 1]
        da = clip(da, 0.0f, 1.0f);
        db = clip(db, 0.0f, 1.0f);
        dc = clip(dc, 0.0f, 1.0f);
    }
};

} // namespace FOC

#endif