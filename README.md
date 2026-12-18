# CodePortfolio · 个人代码练习集

平时写代码留下的东西：C 语言算法与数据结构、STM32 寄存器级驱动、C++ 课程实践、
Qt 网络通信工具、Linux 网络编程、以及几个配套小工具。按主题分目录，每个目录都有
自己的 README 和构建方式，绝大多数代码在本地实际编译/运行验证过。

> 说明：这是**练习、课程实践与自学代码**的合集，不是公司项目源码。
> 公司项目的自研 Bootloader / OTA 部分在另一个仓库
> [IGP-OTA-Terminal](https://github.com/hawen7/IGP-OTA-Terminal)。
> 所有配置文件里的 WiFi 密码、平台 Token 均已替换为占位符。

## 目录

| 目录 | 语言 | 内容 | 本地验证 |
| --- | --- | --- | --- |
| `c-algorithms/` | C11 | 环形缓冲、链表、CRC8/16/32、排序、滤波、增量式 PID + 3 组断言测试 | `make test` 全通过 |
| `stm32-drivers/` | C11 | STM32F407 寄存器级 BSP（GPIO/USART/ADC/DMA/TIM/I2C/SPI/IWDG）+ Modbus-RTU 与帧解析状态机 | `make check` 零警告 |
| `cpp-practice/` | C++17 | 命令行学生管理系统（分层 + STL + CSV 持久化）、RAII/模板/STL/并发四个专题 | CMake 构建 + 实际运行 |
| `qt-toolbox/` | C++17 / Qt6 | TCP、UDP、HTTP、MQTT(手工组包)、QSerialPort 五个通信 demo | Qt6.11 + MinGW 构建 + MQTT 自测 |
| `linux-network/` | C11 / POSIX | epoll ET、select 对照、非阻塞 connect、线程池、mmap 文件 I/O | Linux 下 `make` + 冒烟脚本 |
| `python-tools/` | Python3 | 串口日志解析、CSV 合并、固件补齐与 CRC32 打包 | 标准库，直接运行 |
| `od-prep/` | C11 | 核心代码模式机考工具库（动态数组/栈/环形队列/链式哈希/字符串分割/比较器）+ 11 类母题模板（双指针/字符串/哈希/多级排序/模拟贪心/单调栈/滑动窗口/区间合并/网格 BFS/背包 DP/二分答案）+ 刷题记录表模板 | `make test` 12 组自测全通过、零警告 |
| `leetcode/` | C11 | 力扣刷题记录：按考点排到规划周次的题单、逐题原始代码与水平分析、可编译的正解与边界自测、当前练习题骨架 | `make test` 零警告，正解 8/8 通过；`make practice` 跑练习骨架 |
| `docs/` | — | 构建验证记录、代码讲解提纲 | — |

## 与简历技能的对应

| 简历里的说法 | 这里能看到的证据 |
| --- | --- |
| 环形缓冲、常用数据结构、CRC 校验机制 | `c-algorithms/` |
| 常用算法与数据结构、持续写代码的习惯 | `leetcode/`（逐题记录与水平追踪）、`od-prep/`（母题模板） |
| ADC 规则组 + TIM TRGO + DMA 双缓冲、VREFINT 自校准 | `stm32-drivers/bsp/src/adc.c` |
| 粘包/丢包/异常数据处理、3.5T 帧间隔、Modbus-RTU | `stm32-drivers/app/` |
| Socket / TCP/IP / select / epoll、进程线程 | `linux-network/` |
| MQTT 手工组包 | `qt-toolbox/mqtt/mqtt_packet.cpp` |
| C++ / Qt 课程基础 | `cpp-practice/`、`qt-toolbox/` |
| Git、CMake、Makefile、测试文档 | 各目录构建文件与 `docs/` |

## 快速验证

```bash
# C 算法
cd c-algorithms && make test
# 机考 C 工具库与母题模板
cd od-prep && make test
# 力扣刷题记录与自测
cd leetcode && make test
# C++ 与 Qt（需要 Qt6 + MinGW）
cd cpp-practice && cmake -S . -B build -G "MinGW Makefiles" && cmake --build build
cd qt-toolbox   && cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH=<Qt6>/mingw_64 && cmake --build build
# Linux 网络
cd linux-network && make && bash scripts/smoke_test.sh
```

详细的编译输出与运行结果见 `docs/构建与验证记录.md`。
