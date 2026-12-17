#include "pid.h"

void pid_init(pid_inc_t *pid, int32_t kp, int32_t ki, int32_t kd,
              int32_t out_min, int32_t out_max)
{
    if (!pid) return;
    pid->kp_x100 = kp; pid->ki_x100 = ki; pid->kd_x100 = kd;
    pid->e_prev1 = 0;  pid->e_prev2 = 0;
    pid->out = 0;
    pid->out_min = out_min; pid->out_max = out_max;
    pid->soft_start_ticks = 0; pid->tick = 0; pid->step_limit = 0;
}

/* du = Kp*(e-e1) + Ki*e + Kd*(e-2e1+e2)，系数放大 100 倍用定点 */
int32_t pid_calc(pid_inc_t *pid, int32_t setpoint, int32_t feedback)
{
    int32_t e = setpoint - feedback;
    int64_t du = (int64_t)pid->kp_x100 * (e - pid->e_prev1)
               + (int64_t)pid->ki_x100 * e
               + (int64_t)pid->kd_x100 * (e - 2 * pid->e_prev1 + pid->e_prev2);
    du /= 100;

    if (pid->soft_start_ticks && pid->tick < pid->soft_start_ticks && pid->step_limit > 0) {
        if (du >  pid->step_limit) du =  pid->step_limit;
        if (du < -pid->step_limit) du = -pid->step_limit;
        ++pid->tick;
    }

    int64_t next = (int64_t)pid->out + du;
    /* 抗积分饱和：只在未饱和时推进误差历史，饱和且同向时冻结积分 */
    if (next > pid->out_max)      next = pid->out_max;
    else if (next < pid->out_min) next = pid->out_min;
    else {
        pid->e_prev2 = pid->e_prev1;
        pid->e_prev1 = e;
    }
    pid->out = (int32_t)next;
    return pid->out;
}

void pid_reset(pid_inc_t *pid)
{
    if (!pid) return;
    pid->e_prev1 = pid->e_prev2 = 0;
    pid->out = 0; pid->tick = 0;
}
