#ifndef CRC_H
#define CRC_H

#include <stdint.h>
#include <stddef.h>

uint8_t  crc8_maxim(const uint8_t *data, size_t len);
uint16_t crc16_modbus(const uint8_t *data, size_t len);          /* 位运算版 */
uint16_t crc16_modbus_fast(const uint8_t *data, size_t len);     /* 查表版 */
uint32_t crc32_mpeg2(const uint8_t *data, size_t len);           /* 与 STM32 CRC 外设同多项式 */
uint32_t crc32_mpeg2_stream(uint32_t crc, const uint8_t *data, size_t len); /* 分包续算 */

#endif /* CRC_H */
