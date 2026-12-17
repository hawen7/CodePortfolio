#ifndef FRAME_PARSER_H
#define FRAME_PARSER_H
#include <stdint.h>

#define FRAME_HEAD    0xAA55
#define FRAME_MAX_LEN 256

typedef enum { FP_HEAD_H, FP_HEAD_L, FP_LEN, FP_PAYLOAD, FP_CRC_H, FP_CRC_L } fp_state_t;

typedef struct {
    fp_state_t state;
    uint16_t   len;
    uint16_t   idx;
    uint16_t   crc_rx;
    uint8_t    payload[FRAME_MAX_LEN];
    uint32_t   err_head, err_crc, err_len;
} frame_parser_t;

void frame_parser_reset(frame_parser_t *fp);
/* 逐字节喂入，命中完整且 CRC 正确的帧返回 1，调用方用 fp->payload / fp->len */
int  frame_parser_feed(frame_parser_t *fp, uint8_t byte);
void frame_parser_get_stats(const frame_parser_t *fp, uint32_t *head, uint32_t *crc, uint32_t *len);

#endif
