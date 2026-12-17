/* epoll ET + 非阻塞回显服务端 */
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT        19090
#define MAX_EVENTS  1024
#define MAX_CONN    4096
#define BUF_SIZE    4096

typedef struct { int fd; char buf[BUF_SIZE]; size_t len; } conn_t;
static conn_t conns[MAX_CONN];
static int running = 1;

static int set_nonblock(int fd)
{
    int fl = fcntl(fd, F_GETFL, 0);
    return fcntl(fd, F_SETFL, fl | O_NONBLOCK);
}

static void on_signal(int sig) { (void)sig; running = 0; }

static int add_event(int epfd, int fd, uint32_t events)
{
    struct epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.events = events;
    ev.data.fd = fd;
    return epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev);
}

/* ET 模式：必须读到 EAGAIN 才算把本次事件消费干净 */
static void handle_read(int epfd, int fd)
{
    for (;;) {
        char tmp[BUF_SIZE];
        ssize_t n = read(fd, tmp, sizeof(tmp));
        if (n > 0) {
            ssize_t sent = 0;
            while (sent < n) {
                ssize_t w = write(fd, tmp + sent, (size_t)(n - sent));
                if (w < 0) { if (errno == EAGAIN) break; return; }
                sent += w;
            }
            continue;
        }
        if (n == 0) {
            epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
            close(fd);
            if (fd >= 0 && fd < MAX_CONN) conns[fd].fd = -1;
            return;
        }
        if (errno == EINTR) continue;
        if (errno == EAGAIN || errno == EWOULDBLOCK) return;  /* 本次事件读完 */
        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
        close(fd);
        return;
    }
}

int main(void)
{
    signal(SIGPIPE, SIG_IGN);            /* 对端关闭后写不会终止进程 */
    signal(SIGINT, on_signal);
    for (int i = 0; i < MAX_CONN; ++i) conns[i].fd = -1;

    int lfd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0);
    if (lfd < 0) { perror("socket"); return 1; }
    int one = 1;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);
    if (bind(lfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return 1; }
    if (listen(lfd, SOMAXCONN) < 0) { perror("listen"); return 1; }

    int epfd = epoll_create1(EPOLL_CLOEXEC);
    add_event(epfd, lfd, EPOLLIN);       /* 监听 socket 用 LT 即可 */
    struct epoll_event events[MAX_EVENTS];
    printf("epoll ET echo server on %d\n", PORT);

    while (running) {
        int n = epoll_wait(epfd, events, MAX_EVENTS, 1000);
        if (n < 0) { if (errno == EINTR) continue; perror("epoll_wait"); break; }
        for (int i = 0; i < n; ++i) {
            int fd = events[i].data.fd;
            if (fd == lfd) {
                for (;;) {
                    int c = accept4(lfd, NULL, NULL, SOCK_NONBLOCK | SOCK_CLOEXEC);
                    if (c < 0) { if (errno == EAGAIN || errno == EINTR) break; continue; }
                    if (c < MAX_CONN) conns[c].fd = c;
                    add_event(epfd, c, EPOLLIN | EPOLLET | EPOLLRDHUP);
                }
            } else if (events[i].events & (EPOLLIN | EPOLLRDHUP | EPOLLERR | EPOLLHUP)) {
                handle_read(epfd, fd);
            }
        }
    }
    close(epfd); close(lfd);
    return 0;
}
