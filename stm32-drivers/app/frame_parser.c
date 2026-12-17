#include "frame_parser.h"
#include "crc.h"
#include <string.h>

/* 粘包/异常数据处理：状态机 + 超时重同步由调用方在帧间隔定时器里 reset */
void frame_parser_reset(frame_parser_t *fp)
{
    fp->state = FP_HEAD_H;
    fp->len = 0;
    fp->idx = 0;
    fp->crc_rx = 0;
}

int frame_parser_feed(frame_parser_t *fp, uint8_t byte)
{
    switch (fp->state) {
    case FP_HEAD_H:
        if (byte == (uint8_t)(FRAME_HEAD >> 8)) fp->state = FP_HEAD_L;
        else fp->err_head++;
        break;
    case FP_HEAD_L:
        if (byte == (uint8_t)FRAME_HEAD) fp->state = FP_LEN;
        else { fp->err_head++; fp->state = FP_HEAD_H; }
        break;
    case FP_LEN:
        /* 长度字段为 uint8_t，天然不超过 payload[256]，只需拒绝 0 */
        if (byte == 0) { fp->err_len++; fp->state = FP_HEAD_H; }
        else { fp->len = byte; fp->idx = 0; fp->state = FP_PAYLOAD; }
        break;
    case FP_PAYLOAD:
        fp->payload[fp->idx++] = byte;
        if (fp->idx == fp->len) fp->state = FP_CRC_H;
        break;
    case FP_CRC_H:
        fp->crc_rx = (uint16_t)byte << 8;
        fp->state = FP_CRC_L;
        break;
    case FP_CRC_L: {
        fp->crc_rx |= byte;
        uint8_t buf[FRAME_MAX_LEN + 3];
        buf[0] = (uint8_t)(FRAME_HEAD >> 8);
        buf[1] = (uint8_t)FRAME_HEAD;
        buf[2] = (uint8_t)fp->len;
        memcpy(buf + 3, fp->payload, fp->len);
        uint16_t calc = crc16_modbus_fast(buf, (uint32_t)fp->len + 3u);
        int ok = (calc == fp->crc_rx);
        if (!ok) fp->err_crc++;
        frame_parser_reset(fp);
        return ok ? 1 : 0;
    }
    default:
        frame_parser_reset(fp);
        break;
    }
    return 0;
}

void frame_parser_get_stats(const frame_parser_t *fp, uint32_t *head, uint32_t *crc, uint32_t *len)
{
    if (head) *head = fp->err_head;
    if (crc)  *crc  = fp->err_crc;
    if (len)  *len  = fp->err_len;
}
