#include "modbus_rtu.h"
#include "crc.h"
#include <string.h>

static uint32_t append_crc(uint8_t *out, uint32_t n)
{
    uint16_t c = crc16_modbus_fast(out, n);
    out[n++] = (uint8_t)c;           /* Modbus CRC 低字节在前 */
    out[n++] = (uint8_t)(c >> 8);
    return n;
}

static int check_crc(const uint8_t *frame, uint32_t len)
{
    if (len < 4) return 0;
    uint16_t c = crc16_modbus_fast(frame, len - 2);
    return (uint8_t)c == frame[len - 2] && (uint8_t)(c >> 8) == frame[len - 1];
}

uint32_t modbus_build_read_req(uint8_t slave, uint16_t start, uint16_t qty, uint8_t *out)
{
    out[0] = slave; out[1] = MB_FUNC_READ_HOLDING;
    out[2] = start >> 8; out[3] = start;
    out[4] = qty >> 8;   out[5] = qty;
    return append_crc(out, 6);
}

uint32_t modbus_build_write_single(uint8_t slave, uint16_t addr, uint16_t value, uint8_t *out)
{
    out[0] = slave; out[1] = MB_FUNC_WRITE_SINGLE;
    out[2] = addr >> 8; out[3] = addr;
    out[4] = value >> 8; out[5] = value;
    return append_crc(out, 6);
}

uint32_t modbus_build_write_multi(uint8_t slave, uint16_t start, uint16_t qty,
                                  const uint16_t *values, uint8_t *out)
{
    out[0] = slave; out[1] = MB_FUNC_WRITE_MULTI;
    out[2] = start >> 8; out[3] = start;
    out[4] = qty >> 8;   out[5] = qty;
    out[6] = (uint8_t)(qty * 2u);
    uint32_t n = 7;
    for (uint16_t i = 0; i < qty; ++i) {
        out[n++] = values[i] >> 8;
        out[n++] = values[i];
    }
    return append_crc(out, n);
}

int modbus_parse_response(const uint8_t *frame, uint32_t len, modbus_ctx_t *ctx)
{
    if (!check_crc(frame, len)) return -1;
    if (frame[1] == MB_FUNC_READ_HOLDING) {
        uint8_t n = frame[2];
        if (n & 1u || (uint32_t)n + 5u != len) return -2;
        for (uint8_t i = 0; i < n / 2u && i < 64; ++i)
            ctx->regs[i] = (uint16_t)((frame[3 + 2u * i] << 8) | frame[4 + 2u * i]);
        return n / 2u;
    }
    if (frame[1] == 0x83 || frame[1] == 0x86 || frame[1] == 0x90) return -3; /* 异常响应 */
    return 0;
}

/* 从机侧：按功能码读写本地寄存器镜像并组应答帧 */
int modbus_handle_request(modbus_ctx_t *ctx, const uint8_t *req, uint32_t len, uint8_t *resp)
{
    if (!check_crc(req, len)) return -1;
    if (req[0] != ctx->slave && req[0] != 0) return 0;   /* 非本机地址且非广播 */
    uint16_t addr = (uint16_t)((req[2] << 8) | req[3]);
    switch (req[1]) {
    case MB_FUNC_READ_HOLDING: {
        uint16_t qty = (uint16_t)((req[4] << 8) | req[5]);
        if (addr + qty > 64 || qty > 125) return -2;
        uint32_t n = 0;
        resp[n++] = ctx->slave; resp[n++] = req[1]; resp[n++] = qty * 2u;
        for (uint16_t i = 0; i < qty; ++i) {
            resp[n++] = ctx->regs[addr + i] >> 8;
            resp[n++] = ctx->regs[addr + i];
        }
        return (int)append_crc(resp, n);
    }
    case MB_FUNC_WRITE_SINGLE: {
        if (addr >= 64) return -2;
        ctx->regs[addr] = (uint16_t)((req[4] << 8) | req[5]);
        memcpy(resp, req, 6);
        return (int)append_crc(resp, 6);
    }
    case MB_FUNC_WRITE_MULTI: {
        uint16_t qty = (uint16_t)((req[4] << 8) | req[5]);
        if (addr + qty > 64) return -2;
        for (uint16_t i = 0; i < qty; ++i)
            ctx->regs[addr + i] = (uint16_t)((req[7 + 2u * i] << 8) | req[8 + 2u * i]);
        resp[0] = ctx->slave; resp[1] = req[1];
        resp[2] = req[2]; resp[3] = req[3]; resp[4] = req[4]; resp[5] = req[5];
        return (int)append_crc(resp, 6);
    }
    default:
        resp[0] = ctx->slave; resp[1] = (uint8_t)(req[1] | 0x80); resp[2] = 0x01;
        return (int)append_crc(resp, 3);
    }
}

/* 3.5 个字符时间（11 位/字符），波特率 >19200 时固定 1750us */
uint32_t modbus_t35_us(uint32_t baud)
{
    if (baud > 19200u) return 1750u;
    return (uint32_t)((11ULL * 3500000ULL) / baud);
}
