#!/usr/bin/env bash
# 起 epoll 服务端 -> 跑客户端 -> 校验回显 -> 清理
set -e
make >/dev/null
./epoll_echo_server > /tmp/echo_server.log 2>&1 &
SRV=$!
trap 'kill $SRV 2>/dev/null || true' EXIT
sleep 0.3
timeout 6 ./tcp_client > /tmp/tcp_client.log 2>&1 || true
if grep -q "echo:" /tmp/tcp_client.log; then
    echo "smoke test PASS"
    head -5 /tmp/tcp_client.log
else
    echo "smoke test FAIL"
    cat /tmp/tcp_client.log
    exit 1
fi
