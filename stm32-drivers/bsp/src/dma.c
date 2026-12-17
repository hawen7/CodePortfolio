#include "dma.h"

/*
 * ADC1 -> DMA2 Stream0 Channel0，双缓冲循环模式。
 * M0AR/M1AR 必须指向主 SRAM(0x2000xxxx)，CCM 不可被 DMA 访问。
 */
void bsp_dma_double_buffer_init(DMA_Stream_TypeDef *stream, uint32_t periph_addr,
                                uint16_t *m0, uint16_t *m1, uint32_t size_words)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;
    stream->CR &= ~DMA_CR_EN;
    while (stream->CR & DMA_CR_EN) {}
    stream->PAR  = periph_addr;
    stream->M0AR = (uint32_t)(uintptr_t)m0;
    stream->M1AR = (uint32_t)(uintptr_t)m1;
    stream->NDTR = size_words;
    stream->FCR  = 0;                                   /* 直接模式，不用 FIFO */
    stream->CR = DMA_CR_CHSEL0 | DMA_CR_MINC | DMA_CR_PSIZE_16 | DMA_CR_MSIZE_16
               | DMA_CR_CIRC | DMA_CR_DBM | DMA_CR_HTIE | DMA_CR_TCIE;
    stream->CR |= DMA_CR_EN;
}

dma_buf_id_t bsp_dma_current_target(DMA_Stream_TypeDef *stream)
{
    return (stream->CR & DMA_CR_DBM) ? (dma_buf_id_t)((stream->CR >> 19) & 1u)
                                     : DMA_BUF_M0;
}

/* DMA2 LISR/HISR 每 stream 占 6 位：FEIF/HTIF/TCIF/TEIF/DMEIF ... */
uint32_t bsp_dma_irq_flags(DMA_TypeDef *dma, uint8_t stream_no)
{
    volatile uint32_t *isr = (stream_no < 4) ? &dma->LISR : &dma->HISR;
    uint32_t sh = (stream_no % 4u) * 8u + (stream_no % 4u >= 2u ? 4u : 0u);
    return (*isr >> sh) & 0x3FUL;
}

void bsp_dma_clear_flags(DMA_TypeDef *dma, uint8_t stream_no, uint32_t flags)
{
    volatile uint32_t *ifcr = (stream_no < 4) ? &dma->LIFCR : &dma->HIFCR;
    uint32_t sh = (stream_no % 4u) * 8u + (stream_no % 4u >= 2u ? 4u : 0u);
    *ifcr = (flags & 0x3FUL) << sh;
}
