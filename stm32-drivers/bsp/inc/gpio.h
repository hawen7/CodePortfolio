#ifndef BSP_GPIO_H
#define BSP_GPIO_H
#include <stdint.h>
#include "mcu_regs.h"

typedef enum { GPIO_MODE_IN = 0, GPIO_MODE_OUT = 1, GPIO_MODE_AF = 2, GPIO_MODE_AN = 3 } gpio_mode_t;
typedef enum { GPIO_PULL_NONE = 0, GPIO_PULL_UP = 1, GPIO_PULL_DOWN = 2 } gpio_pull_t;
typedef enum { GPIO_SPEED_LOW = 0, GPIO_SPEED_MED = 1, GPIO_SPEED_HIGH = 2, GPIO_SPEED_MAX = 3 } gpio_speed_t;

void bsp_gpio_clock_enable(GPIO_TypeDef *port);
void bsp_gpio_config(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode,
                     gpio_pull_t pull, gpio_speed_t speed, uint8_t af);
void bsp_gpio_set(GPIO_TypeDef *port, uint8_t pin);
void bsp_gpio_clear(GPIO_TypeDef *port, uint8_t pin);
void bsp_gpio_toggle(GPIO_TypeDef *port, uint8_t pin);
uint8_t bsp_gpio_read(GPIO_TypeDef *port, uint8_t pin);
#endif
