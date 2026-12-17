#!/usr/bin/env bash
# 起 epoll 服务端 -> 跑客户端 -> 校验回显 -> 清理
# 从任意目录调用都可以：脚本会先切到 linux-network/
set -e
cd "$(dirname "$0")/.."

make >/dev/null
./epoll_echo_server > /tmp/echo_server.log 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null || true' EXIT
sleep 0.3

# 服务端若 bind 失败（端口 19090 被占）会直接退出，先确认它还活着
if ! kill -0 "$SRV" 2>/dev/null; then
    echo "smoke test FAIL: server not running"
    cat /tmp/echo_server.log
    exit 1
fi

# 客户端传 2 表示连 2 轮后自行退出，timeout 仅作兜底
timeout 10 ./tcp_client 2 > /tmp/tcp_client.log 2>&1 || true
if grep -q "echo:" /tmp/tcp_client.log; then
    echo "smoke test PASS"
    head -5 /tmp/tcp_client.log
else
    echo "smoke test FAIL"
    cat /tmp/tcp_client.log
    exit 1
fi
