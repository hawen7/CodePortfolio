#include "ring_buffer.h"

int rb_init(rb_t *rb, uint8_t *storage, uint32_t cap)
{
    if (!rb || !storage || cap < 2) return -1;
    rb->buf  = storage;
    rb->cap  = cap;
    rb->head = 0;
    rb->tail = 0;
    return 0;
}

void rb_reset(rb_t *rb)
{
    if (!rb) return;
    rb->head = 0;
    rb->tail = 0;
}

static uint32_t next_idx(const rb_t *rb, uint32_t i)
{
    return (i + 1u == rb->cap) ? 0u : i + 1u;
}

uint32_t rb_len(const rb_t *rb)
{
    if (!rb) return 0;
    uint32_t head = rb->head, tail = rb->tail;
    return (head >= tail) ? (head - tail) : (rb->cap - tail + head);
}

uint32_t rb_free(const rb_t *rb)
{
    if (!rb) return 0;
    return rb->cap - 1u - rb_len(rb);
}

int rb_full(const rb_t *rb)  { return rb_free(rb) == 0u; }
int rb_empty(const rb_t *rb) { return rb && rb->head == rb->tail; }

int rb_put(rb_t *rb, uint8_t byte)
{
    if (!rb || !rb->buf) return -1;
    uint32_t next = next_idx(rb, rb->head);
    if (next == rb->tail) return -1;          /* full, 丢弃而不是覆盖 */
    rb->buf[rb->head] = byte;
    rb->head = next;                          /* 先写数据再发布 head */
    return 0;
}

int rb_get(rb_t *rb, uint8_t *byte)
{
    if (!rb || !byte || rb_empty(rb)) return -1;
    *byte = rb->buf[rb->tail];
    rb->tail = next_idx(rb, rb->tail);        /* 先取数据再发布 tail */
    return 0;
}

uint32_t rb_write(rb_t *rb, const uint8_t *data, uint32_t len)
{
    uint32_t n = 0;
    if (!rb || !data) return 0;
    uint32_t space = rb_free(rb);
    if (len > space) len = space;
    uint32_t head = rb->head;
    while (n < len) {
        rb->buf[head] = data[n++];
        head = next_idx(rb, head);
    }
    rb->head = head;                          /* 一次性发布，减少竞态窗口 */
    return n;
}

uint32_t rb_read(rb_t *rb, uint8_t *out, uint32_t len)
{
    uint32_t n = 0;
    if (!rb || !out) return 0;
    uint32_t avail = rb_len(rb);
    if (len > avail) len = avail;
    uint32_t tail = rb->tail;
    while (n < len) {
        out[n++] = rb->buf[tail];
        tail = next_idx(rb, tail);
    }
    rb->tail = tail;
    return n;
}
