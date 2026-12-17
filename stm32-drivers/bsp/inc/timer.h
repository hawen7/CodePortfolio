#ifndef BSP_TIMER_H
#define BSP_TIMER_H
#include <stdint.h>
#include "mcu_regs.h"

void bsp_tim_trgo_init(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t freq_hz);
void bsp_tim_pwm_init(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t freq_hz, uint8_t ch);
void bsp_tim_pwm_set_duty(TIM_TypeDef *tim, uint8_t ch, uint16_t duty_x1000);
void bsp_tim_oneshot_us(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t us);

#endif
