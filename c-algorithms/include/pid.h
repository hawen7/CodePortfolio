#ifndef PID_H
#define PID_H

#include <stdint.h>

/* 增量式 PID：输出为控制量增量，天然适合 PWM 占空比递推 */
typedef struct {
    int32_t kp_x100, ki_x100, kd_x100;
    int32_t e_prev1, e_prev2;
    int32_t out;
    int32_t out_min, out_max;
    uint16_t soft_start_ticks;   /* 软启动：前 N 拍限制单次增量 */
    uint16_t tick;
    int32_t  step_limit;
} pid_inc_t;

void    pid_init(pid_inc_t *pid, int32_t kp, int32_t ki, int32_t kd,
                 int32_t out_min, int32_t out_max);
int32_t pid_calc(pid_inc_t *pid, int32_t setpoint, int32_t feedback);
void    pid_reset(pid_inc_t *pid);

#endif /* PID_H */
