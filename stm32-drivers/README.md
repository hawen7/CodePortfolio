# stm32-drivers · STM32F407 寄存器级驱动与协议层

不依赖 HAL/CubeMX 生成代码，直接按 RM0090 参考手册的寄存器布局写的一套精简 BSP，
配合应用层协议代码组成一个完整的采集终端骨架。目标是练习"看手册 → 配寄存器 →
写驱动 → 做协议"这条链路，而不是堆砌库函数调用。

## 目录

```
bsp/inc/mcu_regs.h    寄存器结构体映射与位定义（CMSIS 风格）
bsp/inc/*.h           各外设接口
bsp/src/*.c           GPIO / USART / ADC / DMA / TIM / I2C / SPI / IWDG
app/frame_parser.*    帧头+长度+CRC 的状态机解析器，处理粘包/异常数据
app/modbus_rtu.*      0x03/0x06/0x10 组包解析、3.5T 帧间隔、超时重传
app/main.c            初始化流程与"中断置标志、主循环做业务"的解耦结构
```

## 设计要点

- **采样链**：TIM2 TRGO 硬件触发 ADC1 规则组 8 通道扫描，DMA2 Stream0 双缓冲；
  半传输/传输完成中断只置标志，滤波、标定、PID 全部在主循环执行。
- **DMA 缓冲放主 SRAM**：CCM(0x10000000) 只有 CPU 经 D-Bus 能访问，DMA 到不了，
  所以 `adc_dma_buf` 用 `__attribute__((section(".sram")))` 之类手段放在 0x20000000 段。
- **串口接收**：USART 中断把字节塞进 `ring_buffer`（见 c-algorithms），
  主循环用状态机解析，避免中断里做协议。
- **RS485 方向控制**：发送完成中断里拉低 DE，配合定时器实现 3.5T 帧间隔。

## 构建

```bash
make check    # 用 host gcc -fsyntax-only 校验全部源码语法，不链接不运行
make          # 需要 arm-none-eabi-gcc，产出 elf/hex（链接脚本需按实际芯片补充）
```

`make check` 只做静态语法检查，因此可以在 PC 上跑；真正烧录需要
arm-none-eabi 工具链、启动文件与对应 STM32F407ZGT6 的链接脚本。
