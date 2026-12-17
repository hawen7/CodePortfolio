#ifndef BSP_DMA_H
#define BSP_DMA_H
#include <stdint.h>
#include "mcu_regs.h"

typedef enum { DMA_BUF_M0 = 0, DMA_BUF_M1 = 1 } dma_buf_id_t;

void bsp_dma_double_buffer_init(DMA_Stream_TypeDef *stream, uint32_t periph_addr,
                               uint16_t *m0, uint16_t *m1, uint32_t size_words);
dma_buf_id_t bsp_dma_current_target(DMA_Stream_TypeDef *stream);
uint32_t     bsp_dma_irq_flags(DMA_TypeDef *dma, uint8_t stream_no);
void         bsp_dma_clear_flags(DMA_TypeDef *dma, uint8_t stream_no, uint32_t flags);

#endif
