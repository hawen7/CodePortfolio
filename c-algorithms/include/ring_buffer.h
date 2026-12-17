#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>

/*
 * 单生产者 / 单消费者字节环形缓冲。
 * head 只由生产者写，tail 只由消费者写，两边各自读对方的变量，
 * 因此在 "中断收 + 主循环取" 这种模型下无需关中断。
 * 代价：留一个字节不用，容量 cap 实际可存 cap-1 字节。
 */
typedef struct {
    uint8_t          *buf;
    uint32_t          cap;
    volatile uint32_t head;
    volatile uint32_t tail;
} rb_t;

int      rb_init(rb_t *rb, uint8_t *storage, uint32_t cap);
void     rb_reset(rb_t *rb);
uint32_t rb_len(const rb_t *rb);
uint32_t rb_free(const rb_t *rb);
int      rb_full(const rb_t *rb);
int      rb_empty(const rb_t *rb);
int      rb_put(rb_t *rb, uint8_t byte);
int      rb_get(rb_t *rb, uint8_t *byte);
uint32_t rb_write(rb_t *rb, const uint8_t *data, uint32_t len);
uint32_t rb_read(rb_t *rb, uint8_t *out, uint32_t len);

#endif /* RING_BUFFER_H */
