#include "crc.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    /* Modbus 示例帧 01 03 00 00 00 0A -> 寄存器值 0xCDC5，线上先发 C5 后发 CD */
    const uint8_t frame[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x0A};
    assert(crc16_modbus(frame, sizeof(frame)) == 0xCDC5);
    assert(crc16_modbus_fast(frame, sizeof(frame)) == 0xCDC5);

    const uint8_t s[] = "123456789";
    assert(crc32_mpeg2(s, 9) == 0x0376E6E7u);   /* CRC-32/MPEG2 check value */
    /* 分包续算与一次性结果一致 */
    uint32_t c = crc32_mpeg2_stream(0xFFFFFFFFu, s, 4);
    c = crc32_mpeg2_stream(c, s + 4, 5);
    assert(c == crc32_mpeg2(s, 9));
    assert(crc8_maxim(s, 9) == 0xA1u);
    puts("test_crc OK");
    return 0;
}
