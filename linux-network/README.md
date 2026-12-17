# linux-network · Linux 网络编程与文件 I/O

配合计算机网络、Linux 系统编程课程写的练习代码，覆盖
select / epoll(LT+ET)、非阻塞 connect、线程池、mmap 文件处理。

| 文件 | 内容 |
| --- | --- |
| `epoll_echo_server.c` | epoll ET + 非阻塞 IO + EAGAIN 循环读，单线程事件循环 |
| `select_echo_server.c` | select 版本对照，说明 FD_SETSIZE 与 O(n) 扫描的局限 |
| `tcp_client.c` | 非阻塞 connect + select 超时、心跳保活、断线指数退避重连 |
| `thread_pool.c/.h` | pthread + 互斥锁 + 条件变量 + 任务队列 |
| `file_io_demo.c` | open/fstat/mmap 拷贝文件，逐行解析 CSV |
| `scripts/smoke_test.sh` | 起服务端、跑客户端、校验回显的冒烟脚本（从任意目录调用均可） |

## 构建（Linux / WSL / Ubuntu）

```bash
make
bash scripts/smoke_test.sh
# 也可以单独跑客户端，参数 2 表示连 2 轮后自行退出，不带参数则一直运行
./tcp_client 2
```

冒烟脚本用端口 19090；若被占用会直接报 `server not running`，换个端口即可
（改 `epoll_echo_server.c` 与 `tcp_client.c` 里的 `PORT` / `SERVER_PORT`）。

设计笔记：

- epoll ET 必须把 fd 设为非阻塞，并且 `read()` 要循环到 `EAGAIN`，
  否则剩余数据不会再次触发事件，这是 ET 最常见的坑。
- `SIGPIPE` 必须忽略或用 `MSG_NOSIGNAL`，否则对端关闭后写操作会让进程直接退出。
- select 版本保留是为了对照：fd_set 有 `FD_SETSIZE` 上限，每次调用都要重建集合，
  连接数上千后性能明显不如 epoll。
