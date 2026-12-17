# python-tools · 配套小工具

固件开发时顺手写的小脚本，全部只用 Python 标准库。

| 脚本 | 用途 |
| --- | --- |
| `serial_log_parser.py` | 解析串口工具导出的日志，提取十六进制帧、核对 CRC16、导出 CSV |
| `csv_merge.py` | 合并多份采集 CSV，按首列去重并排序 |
| `firmware_pad.py` | 把固件 bin 补齐到扇区整数倍、计算 CRC32/MPEG2，生成 OTA 头信息 |

```bash
python serial_log_parser.py sample.log -o frames.csv
python csv_merge.py a.csv b.csv -o merged.csv
python firmware_pad.py firmware.bin --sector 4096 --out firmware_ota.bin
```
