#include "crc.h"

/* CRC-8/MAXIM: poly 0x31 (反射 0x8C), init 0x00, xorout 0x00 */
uint8_t crc8_maxim(const uint8_t *data, size_t len)
{
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b)
            crc = (crc & 1u) ? (uint8_t)((crc >> 1) ^ 0x8Cu) : (uint8_t)(crc >> 1);
    }
    return crc;
}

/* Modbus CRC16: poly 0xA001 (反射), init 0xFFFF, 低字节在前 */
uint16_t crc16_modbus(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (int b = 0; b < 8; ++b)
            crc = (crc & 1u) ? (uint16_t)((crc >> 1) ^ 0xA001u) : (uint16_t)(crc >> 1);
    }
    return crc;
}

static const uint16_t crc16_lo[16] = {
    0x0000, 0xC0C1, 0xC181, 0x0140, 0xC301, 0x03C0, 0x0280, 0xC241,
    0xC601, 0x06C0, 0x0780, 0xC741, 0x0500, 0xC5C1, 0xC481, 0x0440
};
static const uint16_t crc16_hi[16] = {
    0x0000, 0xCC01, 0xD801, 0x1400, 0xF001, 0x3C00, 0x2800, 0xE401,
    0xA001, 0x6C00, 0x7800, 0xB401, 0x5000, 0x9C01, 0x8801, 0x4400
};

uint16_t crc16_modbus_fast(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; ++i) {
        uint8_t t = (uint8_t)(crc ^ data[i]);
        crc = (uint16_t)((crc >> 8) ^ crc16_lo[t & 0x0F] ^ crc16_hi[t >> 4]);
    }
    return crc;
}

/* CRC-32/MPEG2: poly 0x04C11DB7, init 0xFFFFFFFF, 非反射, 与 STM32F4 CRC 单元一致 */
uint32_t crc32_mpeg2_stream(uint32_t crc, const uint8_t *data, size_t len)
{
    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint32_t)data[i] << 24;
        for (int b = 0; b < 8; ++b)
            crc = (crc & 0x80000000u) ? (uint32_t)((crc << 1) ^ 0x04C11DB7u) : (uint32_t)(crc << 1);
    }
    return crc;
}

uint32_t crc32_mpeg2(const uint8_t *data, size_t len)
{
    return crc32_mpeg2_stream(0xFFFFFFFFu, data, len);
}
