#include "spi.h"
#include "gpio.h"

#define SPI_CR1_MSTR   (1UL << 2)
#define SPI_CR1_BR_4   (2UL << 3)
#define SPI_CR1_SSI    (1UL << 8)
#define SPI_CR1_SSM    (1UL << 9)
#define SPI_CR1_SPE    (1UL << 6)
#define SPI_SR_TXE     (1UL << 1)
#define SPI_SR_RXNE    (1UL << 0)

void bsp_spi_init(SPI_TypeDef *spi)
{
    if (spi == SPI1) RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;
    spi->CR1 = SPI_CR1_MSTR | SPI_CR1_BR_4 | SPI_CR1_SSM | SPI_CR1_SSI;
    spi->CR1 |= SPI_CR1_SPE;
}

uint8_t bsp_spi_xfer(SPI_TypeDef *spi, uint8_t byte)
{
    while (!(spi->SR & SPI_SR_TXE)) {}
    spi->DR = byte;
    while (!(spi->SR & SPI_SR_RXNE)) {}
    return (uint8_t)spi->DR;
}

static void cs_low(void)  { bsp_gpio_clear(GPIOC, 0); }
static void cs_high(void) { bsp_gpio_set(GPIOC, 0); }

uint16_t bsp_w25q128_read_id(SPI_TypeDef *spi)
{
    cs_low();
    bsp_spi_xfer(spi, 0x90);
    bsp_spi_xfer(spi, 0); bsp_spi_xfer(spi, 0); bsp_spi_xfer(spi, 0);
    uint16_t id = (uint16_t)((bsp_spi_xfer(spi, 0xFF) << 8) | bsp_spi_xfer(spi, 0xFF));
    cs_high();
    return id;
}

int bsp_w25q128_read(SPI_TypeDef *spi, uint32_t addr, uint8_t *out, uint32_t len)
{
    cs_low();
    bsp_spi_xfer(spi, 0x03);
    bsp_spi_xfer(spi, (uint8_t)(addr >> 16));
    bsp_spi_xfer(spi, (uint8_t)(addr >> 8));
    bsp_spi_xfer(spi, (uint8_t)addr);
    for (uint32_t i = 0; i < len; ++i) out[i] = bsp_spi_xfer(spi, 0xFF);
    cs_high();
    return (int)len;
}

/* 页写不能超过 256 字节且不跨页，跨页由调用方拆分 */
int bsp_w25q128_page_program(SPI_TypeDef *spi, uint32_t addr, const uint8_t *data, uint32_t len)
{
    uint32_t remain = 256u - (addr & 0xFFu);
    if (len > remain) len = remain;
    cs_low();
    bsp_spi_xfer(spi, 0x02);
    bsp_spi_xfer(spi, (uint8_t)(addr >> 16));
    bsp_spi_xfer(spi, (uint8_t)(addr >> 8));
    bsp_spi_xfer(spi, (uint8_t)addr);
    for (uint32_t i = 0; i < len; ++i) bsp_spi_xfer(spi, data[i]);
    cs_high();
    return (int)len;
}
