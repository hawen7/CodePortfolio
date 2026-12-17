#ifndef BSP_I2C_H
#define BSP_I2C_H
#include <stdint.h>
#include "mcu_regs.h"

void bsp_i2c_init(I2C_TypeDef *i2c, uint32_t pclk_hz, uint32_t scl_hz);
int  bsp_i2c_write(I2C_TypeDef *i2c, uint8_t addr7, const uint8_t *data, uint32_t len);
int  bsp_i2c_read(I2C_TypeDef *i2c, uint8_t addr7, uint8_t *out, uint32_t len);
int  bsp_sht30_read(I2C_TypeDef *i2c, int32_t *temp_x100, int32_t *rh_x100);

#endif
