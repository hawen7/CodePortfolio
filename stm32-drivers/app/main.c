#include <stdint.h>
#include "mcu_regs.h"
#include "gpio.h"
#include "usart.h"
#include "adc.h"
#include "dma.h"
#include "timer.h"
#include "i2c.h"
#include "spi.h"
#include "iwdg.h"
#include "frame_parser.h"
#include "modbus_rtu.h"
#include "filter.h"
#include "pid.h"

#define SAMPLE_CH        8
#define BUF_WORDS        (SAMPLE_CH * 64)
#define RS485_DE_PIN     8

/* 双缓冲必须位于主 SRAM；CCM(0x10000000) 不可被 DMA 访问 */
static uint16_t adc_buf0[BUF_WORDS] __attribute__((section(".bss.sram")));
static uint16_t adc_buf1[BUF_WORDS] __attribute__((section(".bss.sram")));
static uint8_t  rx_storage[512];
static usart_dev_t console;
static modbus_ctx_t mb;
static frame_parser_t fp;
static pid_inc_t pid;

volatile uint8_t  dma_half_flag = 0;
volatile uint8_t  dma_full_flag = 0;
volatile uint8_t  t35_flag = 0;

static const uint8_t ch_map[SAMPLE_CH] = {0, 1, 2, 3, 4, 5, 6, 7};

static void rs485_de_low(void) { bsp_gpio_clear(GPIOA, RS485_DE_PIN); }

void DMA2_Stream0_IRQHandler(void)
{
    uint32_t f = bsp_dma_irq_flags(DMA2, 0);
    bsp_dma_clear_flags(DMA2, 0, f);
    if (f & (1UL << 2)) dma_half_flag = 1;     /* HTIF */
    if (f & (1UL << 3)) dma_full_flag = 1;     /* TCIF */
}

void TIM4_IRQHandler(void)
{
    if (TIM4->SR & TIM_SR_UIF) { TIM4->SR &= ~TIM_SR_UIF; t35_flag = 1; }
}

void USART2_IRQHandler(void) { bsp_usart_irq_handler(&console); }

static void process_samples(const uint16_t *buf, uint32_t words)
{
    int32_t win[SAMPLE_CH];
    for (uint32_t base = 0; base + SAMPLE_CH <= words; base += SAMPLE_CH) {
        for (int c = 0; c < SAMPLE_CH; ++c) win[c] = buf[base + c];
        int32_t mv = two_point_calib(win[0], 0, 4095, 0, 10000);
        mb.regs[0] = (uint16_t)(mv & 0xFFFF);
        int32_t duty = pid_calc(&pid, 3000, win[1]);   /* PT100 设备仓温度闭环 */
        bsp_tim_pwm_set_duty(TIM3, 1, (uint16_t)(duty > 1000 ? 1000 : duty));
    }
}

static void poll_uart(void)
{
    uint8_t tmp[64];
    uint32_t n = bsp_usart_read(&console, tmp, sizeof(tmp));
    for (uint32_t i = 0; i < n; ++i) {
        if (frame_parser_feed(&fp, tmp[i])) {
            uint8_t resp[MB_MAX_FRAME];
            int r = modbus_handle_request(&mb, fp.payload, fp.len, resp);
            if (r > 0) {
                bsp_gpio_set(GPIOA, RS485_DE_PIN);       /* DE 拉高进入发送 */
                bsp_usart_write(&console, resp, (uint32_t)r);
                bsp_tim_oneshot_us(TIM4, PCLK1_HZ, modbus_t35_us(console.baud));
            }
        }
    }
}

int main(void)
{
    SCB_VTOR = 0x08000000UL;                          /* 向量表基址，Bootloader 跳转后需重定位 */
    bsp_gpio_clock_enable(GPIOA);
    bsp_gpio_clock_enable(GPIOC);
    bsp_gpio_config(GPIOA, 2, GPIO_MODE_AF, GPIO_PULL_UP, GPIO_SPEED_HIGH, 7);  /* USART2 TX */
    bsp_gpio_config(GPIOA, 3, GPIO_MODE_AF, GPIO_PULL_UP, GPIO_SPEED_HIGH, 7);  /* USART2 RX */
    bsp_gpio_config(GPIOA, RS485_DE_PIN, GPIO_MODE_OUT, GPIO_PULL_NONE, GPIO_SPEED_HIGH, 0);
    rs485_de_low();

    if (bsp_usart_init(&console, USART2, 9600, rx_storage, sizeof(rx_storage)) != 0)
        while (1) {}
    console.on_tx_complete = rs485_de_low;

    bsp_i2c_init(I2C1, PCLK1_HZ, 100000);
    bsp_spi_init(SPI1);
    bsp_tim_pwm_init(TIM3, PCLK1_HZ, 10000, 1);
    pid_init(&pid, 120, 10, 5, 0, 1000);
    pid.soft_start_ticks = 50;
    pid.step_limit = 20;

    bsp_adc_scan_init(ch_map, SAMPLE_CH, adc_buf0, adc_buf1, BUF_WORDS);
    bsp_tim_trgo_init(TIM2, PCLK1_HZ, SAMPLE_CH * 1000u);   /* 每通道 1kHz */
    bsp_adc_start();
    frame_parser_reset(&fp);
    mb.slave = 1;
    bsp_iwdg_init(2000);

    for (;;) {
        if (dma_half_flag) { dma_half_flag = 0; process_samples(adc_buf0, BUF_WORDS / 2); }
        if (dma_full_flag) { dma_full_flag = 0; process_samples(adc_buf1, BUF_WORDS / 2); }
        poll_uart();
        if (t35_flag) { t35_flag = 0; frame_parser_reset(&fp); }  /* 帧间隔到，重同步 */
        bsp_iwdg_feed();
    }
}
