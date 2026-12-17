#include "ring_buffer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    uint8_t storage[16];
    rb_t rb;
    assert(rb_init(&rb, storage, sizeof(storage)) == 0);
    assert(rb_empty(&rb));
    assert(rb_free(&rb) == 15);

    uint8_t seq[15], out[15];
    for (uint8_t i = 0; i < 15; ++i) seq[i] = i;
    assert(rb_write(&rb, seq, 15) == 15);
    assert(rb_full(&rb));
    assert(rb_put(&rb, 99) == -1);
    assert(rb_read(&rb, out, 15) == 15);
    assert(memcmp(seq, out, 15) == 0);
    assert(rb_empty(&rb));

    /* 回绕：写 10 取 6 再写 10，验证跨尾部的连续读写 */
    for (uint8_t i = 0; i < 10; ++i) assert(rb_put(&rb, i) == 0);
    for (uint8_t i = 0; i < 6; ++i) { uint8_t b; assert(rb_get(&rb, &b) == 0); assert(b == i); }
    for (uint8_t i = 10; i < 20; ++i) assert(rb_put(&rb, i) == 0);
    assert(rb_len(&rb) == 14);
    for (uint8_t i = 6; i < 20; ++i) { uint8_t b; assert(rb_get(&rb, &b) == 0); assert(b == i); }
    assert(rb_empty(&rb));
    puts("test_ring_buffer OK");
    return 0;
}
