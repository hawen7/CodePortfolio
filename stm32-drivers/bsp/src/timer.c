#include "timer.h"

static void enable_clock(TIM_TypeDef *tim)
{
    if (tim == TIM2) RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    else if (tim == TIM3) RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    else if (tim == TIM4) RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
}

/* 定时器更新事件作为 TRGO 输出，硬件触发 ADC，消除软件启动的采样抖动 */
void bsp_tim_trgo_init(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t freq_hz)
{
    enable_clock(tim);
    uint32_t psc = 1;                                /* 定时器时钟 = pclk * 2 / (psc+1) */
    uint32_t tck = pclk_hz * 2u / (psc + 1u);
    tim->PSC = psc - 1u;
    tim->ARR = (tck / freq_hz) - 1u;
    tim->CR1 = TIM_CR1_ARPE;
    tim->SMCR = TIM_SMCR_MMS_UPDATE;                 /* 更新事件 -> TRGO */
    tim->EGR = TIM_EGR_UG;
    tim->CR1 |= TIM_CR1_CEN;
}

void bsp_tim_pwm_init(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t freq_hz, uint8_t ch)
{
    if (ch < 1 || ch > 4) return;
    enable_clock(tim);
    uint32_t tck = pclk_hz * 2u;
    tim->PSC = 0;
    tim->ARR = (tck / freq_hz) - 1u;
    if (ch <= 2) tim->CCMR1 |= TIM_CCMR1_OC1M_PWM << ((ch - 1u) * 8u);
    else tim->CCMR2 |= TIM_CCMR1_OC1M_PWM << ((ch - 3u) * 8u);
    tim->CCER |= TIM_CCER_CC1E << ((ch - 1u) * 4u);
    tim->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;
}

void bsp_tim_pwm_set_duty(TIM_TypeDef *tim, uint8_t ch, uint16_t duty_x1000)
{
    if (ch < 1 || ch > 4 || duty_x1000 > 1000) return;
    uint32_t ccr = (uint32_t)tim->ARR * duty_x1000 / 1000u;
    tim->CCR[ch - 1u] = ccr;
}

/* Modbus-RTU 3.5 字符时间的一次性定时器；波特率 9600 时约 3.6ms */
void bsp_tim_oneshot_us(TIM_TypeDef *tim, uint32_t pclk_hz, uint32_t us)
{
    enable_clock(tim);
    uint32_t tck = pclk_hz * 2u / 1000000u;         /* 每微秒计数 */
    tim->PSC = 0;
    tim->ARR = tck * us;
    tim->DIER = TIM_DIER_UIE;
    tim->CR1 = TIM_CR1_CEN;
}
