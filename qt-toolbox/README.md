# qt-toolbox · Qt6 网络通信工具集

课程与自学阶段写的几个 Qt 小工具，覆盖 TCP、UDP、HTTP、MQTT、串口五类通信。
每个模块都是独立的控制台 demo，可直接编译运行，不依赖界面文件。

| 模块 | 关键点 |
| --- | --- |
| `tcp/` | QTcpServer/QTcpSocket，粘包按"长度前缀"拆帧，断线自动重连 |
| `udp/` | QUdpSocket 收发数据报，演示无连接通信与广播 |
| `http/` | QNetworkAccessManager 异步 GET，处理重定向与超时 |
| `mqtt/` | **不依赖第三方 MQTT 库**，按 MQTT 3.1.1 手工组包/解包，QTcpSocket 承载 |
| `serial/` | QSerialPort 枚举端口、8N1 配置、帧头+CRC16 解析、超时重连 |
| `common/` | 十六进制转储与带时间戳日志 |

## 构建

```bash
cmake -S . -B build -G "MinGW Makefiles" \
      -DCMAKE_PREFIX_PATH=<Qt6 安装路径>/mingw_64
cmake --build build
build/mqtt/mqtt_demo.exe
```

`mqtt/mqtt_packet.cpp` 是重点：剩余长度变长编码、CONNECT/PUBLISH/SUBSCRIBE/PINGREQ
组包、CONNACK/PUBLISH 解析，全部自己按协议字节写，用来理解"协议栈到底怎么组包"，
与固件里手工 MQTT 组包是同一套思路。

这些 demo 默认 2~3 秒后自动退出，方便 CI 式验证；实际工具里把 `QTimer::singleShot`
那行去掉即可常驻。
