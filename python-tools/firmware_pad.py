#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# 固件 OTA 打包：补齐到扇区整数倍，计算 CRC32/MPEG2（与 STM32 CRC 外设同多项式）。
#
# 输出文件头 16 字节：magic('OTA3') + size(u32 LE) + crc32(u32 LE) + version(u32 LE)
# 之后是补 0xFF 后的镜像；Bootloader 侧按同样顺序校验。
import argparse
import struct
import sys

MAGIC = b"OTA3"
POLY = 0x04C11DB7


def crc32_mpeg2(data: bytes, crc: int = 0xFFFFFFFF) -> int:
    for b in data:
        crc ^= b << 24
        for _ in range(8):
            crc = ((crc << 1) ^ POLY) & 0xFFFFFFFF if crc & 0x80000000 else (crc << 1) & 0xFFFFFFFF
    return crc


def main():
    ap = argparse.ArgumentParser(description="pad firmware and prepend OTA header")
    ap.add_argument("firmware")
    ap.add_argument("--sector", type=int, default=4096)
    ap.add_argument("--version", type=int, default=1)
    ap.add_argument("--out", default="firmware_ota.bin")
    args = ap.parse_args()

    with open(args.firmware, "rb") as f:
        image = f.read()
    padded = len(image) + ((-len(image)) % args.sector)
    body = image + b"\xFF" * (padded - len(image))
    crc = crc32_mpeg2(body)
    header = MAGIC + struct.pack("<III", len(image), crc, args.version)
    with open(args.out, "wb") as f:
        f.write(header)
        f.write(body)
    print(f"orig={len(image)} padded={padded} crc32=0x{crc:08X} v{args.version} -> {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
