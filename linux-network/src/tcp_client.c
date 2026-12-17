/* 非阻塞 connect + select 超时 + 心跳 + 断线指数退避重连 */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_IP   "127.0.0.1"
#define SERVER_PORT 19090
#define CONNECT_TIMEOUT_S 3

static int connect_with_timeout(const char* ip, unsigned short port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    int fl = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, fl | O_NONBLOCK);
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);

    int r = connect(fd, (struct sockaddr*)&addr, sizeof(addr));
    if (r == 0) { fcntl(fd, F_SETFL, fl); return fd; }
    if (errno != EINPROGRESS) { close(fd); return -1; }
    fd_set wset;
    FD_ZERO(&wset); FD_SET(fd, &wset);
    struct timeval tv = {CONNECT_TIMEOUT_S, 0};
    r = select(fd + 1, NULL, &wset, NULL, &tv);
    if (r <= 0) { close(fd); return -1; }
    int err = 0; socklen_t elen = sizeof(err);
    getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &elen);
    if (err) { close(fd); return -1; }
    fcntl(fd, F_SETFL, fl);                 /* 恢复阻塞模式 */
    return fd;
}

int main(int argc, char** argv)
{
    /* 可选参数：连续连接轮数；0（默认）表示一直运行，冒烟脚本传 2 */
    int max_loops = (argc > 1) ? atoi(argv[1]) : 0;
    unsigned int backoff = 1;
    int round = 0;
    int loops = 0;
    for (;;) {
        int fd = connect_with_timeout(SERVER_IP, SERVER_PORT);
        if (fd < 0) {
            printf("connect failed, retry in %us\n", backoff);
            sleep(backoff);
            if (backoff < 30) backoff *= 2;
            continue;
        }
        backoff = 1;
        printf("connected\n");
        for (int i = 0; i < 3; ++i) {
            char msg[64];
            int n = snprintf(msg, sizeof(msg), "heartbeat %d", ++round);
            if (send(fd, msg, (size_t)n, MSG_NOSIGNAL) < 0) break;
            char buf[256];
            ssize_t r = recv(fd, buf, sizeof(buf), 0);
            if (r <= 0) break;
            buf[r] = '\0';
            printf("echo: %s", buf);
            sleep(1);
        }
        close(fd);
        printf("closed, reconnect\n");
        if (max_loops > 0 && ++loops >= max_loops) break;
        sleep(1);
    }
    return 0;
}
