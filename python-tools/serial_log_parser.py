#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# 解析串口日志中的 HEX 帧并校验 CRC16/Modbus，导出 CSV。
#
# 支持的输入行示例：
#     [12:30:09.250] RX AA 55 03 01 02 03 8C 4B
#     [12:30:09.251] RX AA 55 03 04 05 06 11 22   <- CRC 错误的行单独标记
import argparse
import csv
import re
import sys

HEX_RE = re.compile(r"\b(?:0x)?[0-9A-Fa-f]{2}\b")


def crc16_modbus(data: bytes) -> int:
    crc = 0xFFFF
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc


def parse_line(line: str):
    # 返回 (timestamp, bytes, crc_ok) 或 None
    if "RX" not in line and "TX" not in line:
        return None
    ts_m = re.search(r"\[(\d\d:\d\d:\d\d(?:\.\d+)?)\]", line)
    ts = ts_m.group(1) if ts_m else ""
    tokens = HEX_RE.findall(line.split("RX", 1)[-1] if "RX" in line else line.split("TX", 1)[-1])
    data = bytes(int(t, 16) for t in tokens)
    if len(data) < 5:
        return None
    payload, got = data[:-2], data[-2] | (data[-1] << 8)
    return ts, data, crc16_modbus(payload) == got


def main():
    ap = argparse.ArgumentParser(description="parse serial hex log and verify CRC16")
    ap.add_argument("logfile")
    ap.add_argument("-o", "--output", default="frames.csv")
    args = ap.parse_args()

    rows, bad = [], 0
    with open(args.logfile, "r", encoding="utf-8", errors="replace") as f:
        for lineno, line in enumerate(f, 1):
            r = parse_line(line)
            if not r:
                continue
            ts, data, ok = r
            if not ok:
                bad += 1
            rows.append({
                "line": lineno, "time": ts, "length": len(data),
                "hex": " ".join(f"{b:02X}" for b in data), "crc_ok": ok,
            })

    with open(args.output, "w", newline="", encoding="utf-8-sig") as f:
        w = csv.DictWriter(f, fieldnames=["line", "time", "length", "hex", "crc_ok"])
        w.writeheader()
        w.writerows(rows)
    print(f"parsed {len(rows)} frames, {bad} CRC errors -> {args.output}")
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
