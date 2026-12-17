#ifndef BSP_ADC_H
#define BSP_ADC_H
#include <stdint.h>
#include "mcu_regs.h"

#define ADC_CH_COUNT 8

uint16_t bsp_adc_read_vrefint(void);   /* 内部参考电压通道，用于反推 VDDA */
void bsp_adc_scan_init(const uint8_t *channels, uint8_t n,
                       uint16_t *m0, uint16_t *m1, uint32_t buf_words);
void bsp_adc_start(void);
int  bsp_adc_calibrate_vdda_mv(void);

#endif
