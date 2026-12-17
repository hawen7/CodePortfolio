#include "gpio.h"

void bsp_gpio_clock_enable(GPIO_TypeDef *port)
{
    uint32_t bit = 0;
    if (port == GPIOA) bit = RCC_AHB1ENR_GPIOAEN;
    else if (port == GPIOB) bit = RCC_AHB1ENR_GPIOBEN;
    else if (port == GPIOC) bit = RCC_AHB1ENR_GPIOCEN;
    if (bit) RCC->AHB1ENR |= bit;
}

void bsp_gpio_config(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode,
                     gpio_pull_t pull, gpio_speed_t speed, uint8_t af)
{
    if (pin > 15) return;
    uint32_t two = 2u * pin;
    port->MODER   = (port->MODER   & ~(3UL << two)) | ((uint32_t)mode << two);
    port->PUPDR   = (port->PUPDR   & ~(3UL << two)) | ((uint32_t)pull << two);
    port->OSPEEDR = (port->OSPEEDR & ~(3UL << two)) | ((uint32_t)speed << two);
    port->OTYPER &= ~(1UL << pin);                 /* 默认推挽 */
    if (mode == GPIO_MODE_AF) {
        volatile uint32_t *afr = &port->AFR[pin >> 3];
        uint32_t sh = (pin & 7u) * 4u;
        *afr = (*afr & ~(0xFUL << sh)) | ((uint32_t)af << sh);
    }
}

/* BSRR 单寄存器原子置位/复位，避免 ODR 读改写带来的竞态 */
void bsp_gpio_set(GPIO_TypeDef *port, uint8_t pin)   { port->BSRR = 1UL << pin; }
void bsp_gpio_clear(GPIO_TypeDef *port, uint8_t pin) { port->BSRR = 1UL << (pin + 16u); }
void bsp_gpio_toggle(GPIO_TypeDef *port, uint8_t pin)
{
    if (port->ODR & (1UL << pin)) bsp_gpio_clear(port, pin);
    else bsp_gpio_set(port, pin);
}
uint8_t bsp_gpio_read(GPIO_TypeDef *port, uint8_t pin)
{
    return (port->IDR & (1UL << pin)) ? 1u : 0u;
}
