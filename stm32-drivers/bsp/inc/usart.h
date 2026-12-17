#ifndef BSP_USART_H
#define BSP_USART_H
#include <stdint.h>
#include "mcu_regs.h"
#include "ring_buffer.h"

typedef struct {
    USART_TypeDef *usart;
    uint32_t       baud;
    rb_t           rx_rb;
    void         (*on_tx_complete)(void);   /* 用于 RS485 DE 方向切换 */
} usart_dev_t;

int      bsp_usart_init(usart_dev_t *dev, USART_TypeDef *usart, uint32_t baud,
                        uint8_t *rx_storage, uint32_t rx_cap);
void     bsp_usart_putc(usart_dev_t *dev, uint8_t c);
uint32_t bsp_usart_write(usart_dev_t *dev, const uint8_t *data, uint32_t len);
uint32_t bsp_usart_read(usart_dev_t *dev, uint8_t *out, uint32_t len);
void     bsp_usart_irq_handler(usart_dev_t *dev);

#endif
