#ifndef MODBUS_RTU_H
#define MODBUS_RTU_H
#include <stdint.h>

#define MB_FUNC_READ_HOLDING   0x03
#define MB_FUNC_WRITE_SINGLE   0x06
#define MB_FUNC_WRITE_MULTI    0x10
#define MB_MAX_FRAME           256

typedef struct {
    uint8_t  slave;
    uint16_t regs[64];            /* 保持寄存器镜像 */
    uint32_t timeout_cnt;
    uint32_t retry_cnt;
} modbus_ctx_t;

uint32_t modbus_build_read_req(uint8_t slave, uint16_t start, uint16_t qty, uint8_t *out);
uint32_t modbus_build_write_single(uint8_t slave, uint16_t addr, uint16_t value, uint8_t *out);
uint32_t modbus_build_write_multi(uint8_t slave, uint16_t start, uint16_t qty,
                                  const uint16_t *values, uint8_t *out);
int  modbus_parse_response(const uint8_t *frame, uint32_t len, modbus_ctx_t *ctx);
int  modbus_handle_request(modbus_ctx_t *ctx, const uint8_t *req, uint32_t len, uint8_t *resp);
uint32_t modbus_t35_us(uint32_t baud);

#endif
