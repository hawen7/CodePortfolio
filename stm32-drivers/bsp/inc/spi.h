#ifndef BSP_SPI_H
#define BSP_SPI_H
#include <stdint.h>
#include "mcu_regs.h"

void     bsp_spi_init(SPI_TypeDef *spi);
uint8_t  bsp_spi_xfer(SPI_TypeDef *spi, uint8_t byte);
uint16_t bsp_w25q128_read_id(SPI_TypeDef *spi);
int      bsp_w25q128_read(SPI_TypeDef *spi, uint32_t addr, uint8_t *out, uint32_t len);
int      bsp_w25q128_page_program(SPI_TypeDef *spi, uint32_t addr, const uint8_t *data, uint32_t len);

#endif
