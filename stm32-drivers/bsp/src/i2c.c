#include "i2c.h"

#define I2C_CR1_START  (1UL << 8)
#define I2C_CR1_STOP   (1UL << 9)
#define I2C_CR1_ACK    (1UL << 10)
#define I2C_CR1_PE     (1UL << 0)
#define I2C_SR1_SB     (1UL << 0)
#define I2C_SR1_ADDR   (1UL << 1)
#define I2C_SR1_TXE    (1UL << 7)
#define I2C_SR1_RXNE   (1UL << 6)
#define I2C_SR1_BTF    (1UL << 2)

static void enable_clock(I2C_TypeDef *i2c)
{
    if (i2c == I2C1) RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
}

void bsp_i2c_init(I2C_TypeDef *i2c, uint32_t pclk_hz, uint32_t scl_hz)
{
    enable_clock(i2c);
    i2c->CR1 = 0;
    i2c->CR2 = pclk_hz / 1000000u;                  /* FREQ[5:0] in MHz */
    i2c->CCR = (pclk_hz / (scl_hz * 2u)) & 0xFFFUL;
    i2c->TRISE = pclk_hz / 1000000u + 1u;
    i2c->CR1 = I2C_CR1_PE | I2C_CR1_ACK;
}

static int wait_flag(volatile uint32_t *sr, uint32_t mask)
{
    for (volatile uint32_t i = 0; i < 100000u; ++i) if (*sr & mask) return 0;
    return -1;
}

int bsp_i2c_write(I2C_TypeDef *i2c, uint8_t addr7, const uint8_t *data, uint32_t len)
{
    i2c->CR1 |= I2C_CR1_START;
    if (wait_flag(&i2c->SR1, I2C_SR1_SB)) return -1;
    i2c->DR = (uint8_t)(addr7 << 1);
    if (wait_flag(&i2c->SR1, I2C_SR1_ADDR)) return -1;
    (void)i2c->SR2;
    for (uint32_t i = 0; i < len; ++i) {
        if (wait_flag(&i2c->SR1, I2C_SR1_TXE)) return -2;
        i2c->DR = data[i];
    }
    if (wait_flag(&i2c->SR1, I2C_SR1_BTF)) return -3;
    i2c->CR1 |= I2C_CR1_STOP;
    return (int)len;
}

int bsp_i2c_read(I2C_TypeDef *i2c, uint8_t addr7, uint8_t *out, uint32_t len)
{
    i2c->CR1 |= I2C_CR1_ACK | I2C_CR1_START;
    if (wait_flag(&i2c->SR1, I2C_SR1_SB)) return -1;
    i2c->DR = (uint8_t)((addr7 << 1) | 1u);
    if (wait_flag(&i2c->SR1, I2C_SR1_ADDR)) return -1;
    (void)i2c->SR2;
    for (uint32_t i = 0; i < len; ++i) {
        if (i + 1u == len) i2c->CR1 &= ~I2C_CR1_ACK;
        if (wait_flag(&i2c->SR1, I2C_SR1_RXNE)) return -2;
        out[i] = (uint8_t)i2c->DR;
    }
    i2c->CR1 |= I2C_CR1_STOP;
    return (int)len;
}

/* SHT30 单次高精度测量 0x2C06，返回温度/湿度放大 100 倍 */
int bsp_sht30_read(I2C_TypeDef *i2c, int32_t *temp_x100, int32_t *rh_x100)
{
    const uint8_t cmd[] = {0x2C, 0x06};
    uint8_t raw[6];
    if (bsp_i2c_write(i2c, 0x44, cmd, 2) < 0) return -1;
    for (volatile uint32_t d = 0; d < 20000u; ++d) {}
    if (bsp_i2c_read(i2c, 0x44, raw, 6) < 0) return -2;
    uint16_t st = (uint16_t)((raw[0] << 8) | raw[1]);
    uint16_t sr = (uint16_t)((raw[3] << 8) | raw[4]);
    *temp_x100 = (int32_t)((int64_t)17500 * st / 65535) - 4500;
    *rh_x100   = (int32_t)((int64_t)10000 * sr / 65535);
    return 0;
}
