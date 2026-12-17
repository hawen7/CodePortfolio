#ifndef FILTER_H
#define FILTER_H

#include <stdint.h>

int32_t median_filter(int32_t *buf, uint32_t n);       /* 就地排序取中值 */
int32_t lowpass_q15(int32_t prev, int32_t sample, uint16_t alpha_q15);
int32_t oversample_avg(const int32_t *buf, uint32_t n);
int32_t two_point_calib(int32_t adc, int32_t adc_zero, int32_t adc_full,
                        int32_t phy_zero_x100, int32_t phy_full_x100);

#endif /* FILTER_H */
