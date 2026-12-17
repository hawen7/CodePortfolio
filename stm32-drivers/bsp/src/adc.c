#include "adc.h"

static uint8_t s_ch[ADC_CH_COUNT];
static uint8_t s_n;

static void set_sample_time(uint8_t ch, uint32_t cycles_code)
{
    /* 源阻抗大的通道用 480 cycles，降低采样电容充电不足带来的偏低误差 */
    volatile uint32_t *r = (ch < 10) ? &ADC1->SMPR2 : &ADC1->SMPR1;
    uint32_t sh = (ch % 10u) * 3u;
    *r = (*r & ~(7UL << sh)) | (cycles_code << sh);
}

uint16_t bsp_adc_read_vrefint(void)
{
    ADC_COMMON->CCR |= ADC_CCR_TSVREFE;
    set_sample_time(17u, 7u);                        /* 480 cycles */
    ADC1->SQR1 = 0;                                  /* 1 个转换 */
    ADC1->SQR3 = 17u;                                /* 通道 17 = VREFINT */
    ADC1->CR2 |= ADC_CR2_ADON;
    ADC1->CR2 |= ADC_CR2_SWSTART;
    while (!(ADC1->SR & 1u)) {}
    return (uint16_t)ADC1->DR;
}

/*
 * VREFINT 典型 1.21V，出厂校准值在 0x1FFF7A2A。
 * VDDA = 3.3V * VREFINT_CAL / VREFINT_RAW，用它把 ADC 码值换算成真实电压。
 */
int bsp_adc_calibrate_vdda_mv(void)
{
    const uint16_t *cal = (const uint16_t *)0x1FFF7A2AUL;
    uint16_t raw = bsp_adc_read_vrefint();
    if (!raw || !*cal) return 3300;
    return (int)((int64_t)3300 * *cal / raw);
}

void bsp_adc_scan_init(const uint8_t *channels, uint8_t n,
                       uint16_t *m0, uint16_t *m1, uint32_t buf_words)
{
    if (n > ADC_CH_COUNT) n = ADC_CH_COUNT;
    s_n = n;
    for (uint8_t i = 0; i < n; ++i) {
        s_ch[i] = channels[i];
        set_sample_time(channels[i], 7u);            /* 480 cycles */
        if (i < 6) ADC1->SQR3 = (ADC1->SQR3 & ~(0x1FUL << (i * 5u))) | ((uint32_t)channels[i] << (i * 5u));
        else if (i < 12) ADC1->SQR2 = (ADC1->SQR2 & ~(0x1FUL << ((i - 6) * 5u))) | ((uint32_t)channels[i] << ((i - 6) * 5u));
        else ADC1->SQR1 = (ADC1->SQR1 & ~(0x1FUL << ((i - 12) * 5u))) | ((uint32_t)channels[i] << ((i - 12) * 5u));
    }
    ADC1->SQR1 = (ADC1->SQR1 & ~(0xFUL << 20u)) | (((uint32_t)n - 1u) << 20u);

    ADC_COMMON->CCR = ADC_CCR_ADCPRE_4 | ADC_CCR_TSVREFE;
    ADC1->CR2 = ADC_CR2_EOCS | ADC_CR2_DDS | ADC_CR2_DMA
              | ADC_CR2_EXTEN_RISE | ADC_CR2_EXTSEL_TIM2_TRGO;
    /* 双缓冲 DMA 由 bsp_dma_double_buffer_init 配置，periph 指向 ADC1->DR */
    extern void bsp_dma_double_buffer_init(DMA_Stream_TypeDef *, uint32_t, uint16_t *, uint16_t *, uint32_t);
    bsp_dma_double_buffer_init(DMA2_Stream0, (uint32_t)(uintptr_t)&ADC1->DR, m0, m1, buf_words);
}

void bsp_adc_start(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    ADC1->CR2 |= ADC_CR2_ADON;
}
