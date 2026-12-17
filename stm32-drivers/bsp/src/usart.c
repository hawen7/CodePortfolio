#include "usart.h"

static void enable_clock(USART_TypeDef *u)
{
    if (u == USART1) RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    else if (u == USART2) RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
}

int bsp_usart_init(usart_dev_t *dev, USART_TypeDef *usart, uint32_t baud,
                   uint8_t *rx_storage, uint32_t rx_cap)
{
    if (!dev || !usart || baud == 0) return -1;
    if (rb_init(&dev->rx_rb, rx_storage, rx_cap) != 0) return -1;
    dev->usart = usart;
    dev->baud = baud;
    dev->on_tx_complete = 0;

    enable_clock(usart);
    /* BRR = PCLK / baud；USART1 挂 PCLK2，其余挂 PCLK1 */
    uint32_t pclk = (usart == USART1) ? PCLK2_HZ : PCLK1_HZ;
    usart->BRR = pclk / baud;
    usart->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE;
    return 0;
}

void bsp_usart_putc(usart_dev_t *dev, uint8_t c)
{
    while (!(dev->usart->SR & USART_SR_TXE)) {}
    dev->usart->DR = c;
}

uint32_t bsp_usart_write(usart_dev_t *dev, const uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; ++i) bsp_usart_putc(dev, data[i]);
    return len;
}

uint32_t bsp_usart_read(usart_dev_t *dev, uint8_t *out, uint32_t len)
{
    return rb_read(&dev->rx_rb, out, len);
}

/* 中断里只做"取字节入环形缓冲"，不做任何协议解析 */
void bsp_usart_irq_handler(usart_dev_t *dev)
{
    USART_TypeDef *u = dev->usart;
    if (u->SR & USART_SR_RXNE) {
        uint8_t c = (uint8_t)u->DR;
        (void)rb_put(&dev->rx_rb, c);
    }
    if (u->SR & USART_SR_TC) {
        u->SR &= ~USART_SR_TC;
        if (dev->on_tx_complete) dev->on_tx_complete();
    }
}
