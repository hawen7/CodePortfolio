#include "filter.h"
#include "sort.h"
#include <stdlib.h>

/* 中值滤波：复制一份再排序，不破坏原始采样序列 */
int32_t median_filter(int32_t *buf, uint32_t n)
{
    if (!buf || n == 0) return 0;
    int32_t *tmp = (int32_t *)malloc(sizeof(int32_t) * n);
    if (!tmp) return buf[0];
    for (uint32_t i = 0; i < n; ++i) tmp[i] = buf[i];
    /* int32_t 与 int 在主流平台同为 32 位，复用 int 版排序 */
    insertion_sort((int *)tmp, n);
    int32_t mid = tmp[n / 2];
    if ((n & 1u) == 0u) mid = (int32_t)(((int64_t)tmp[n / 2 - 1] + tmp[n / 2]) / 2);
    free(tmp);
    return mid;
}

/* 一阶低通 y = y + alpha*(x-y)，alpha 为 Q15 定点，避免浮点进中断 */
int32_t lowpass_q15(int32_t prev, int32_t sample, uint16_t alpha_q15)
{
    int64_t diff = (int64_t)sample - prev;
    return prev + (int32_t)((diff * alpha_q15) >> 15);
}

/* 过采样：累加后平均，提升 1~2 位有效分辨率 */
int32_t oversample_avg(const int32_t *buf, uint32_t n)
{
    if (!buf || n == 0) return 0;
    int64_t sum = 0;
    for (uint32_t i = 0; i < n; ++i) sum += buf[i];
    return (int32_t)(sum / (int64_t)n);
}

/* 零点/满量程两点标定，物理量放大 100 倍返回，避免浮点 */
int32_t two_point_calib(int32_t adc, int32_t adc_zero, int32_t adc_full,
                        int32_t phy_zero_x100, int32_t phy_full_x100)
{
    if (adc_full == adc_zero) return phy_zero_x100;
    int64_t span = (int64_t)phy_full_x100 - phy_zero_x100;
    return (int32_t)(phy_zero_x100 + (int64_t)(adc - adc_zero) * span / (adc_full - adc_zero));
}
