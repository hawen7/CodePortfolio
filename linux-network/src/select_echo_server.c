/* select 版本回显服务端：与 epoll 版对照，说明 select 的局限 */
#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT     19091
#define BUF_SIZE 4096

int main(void)
{
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    int one = 1;
    setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(PORT);
    if (bind(lfd, (struct sockaddr*)&addr, sizeof(addr)) < 0 || listen(lfd, 128) < 0) return 1;

    fd_set allset, rset;
    FD_ZERO(&allset);
    FD_SET(lfd, &allset);
    int maxfd = lfd;
    printf("select echo server on %d (FD_SETSIZE=%d)\n", PORT, FD_SETSIZE);

    for (;;) {
        rset = allset;                       /* select 每次会改写集合，必须重建 */
        int n = select(maxfd + 1, &rset, NULL, NULL, NULL);
        if (n < 0) { if (errno == EINTR) continue; break; }
        if (FD_ISSET(lfd, &rset)) {
            int c = accept(lfd, NULL, NULL);
            if (c >= 0) {
                if (c >= FD_SETSIZE) { close(c); }   /* 硬上限 */
                else { FD_SET(c, &allset); if (c > maxfd) maxfd = c; }
            }
            if (--n == 0) continue;
        }
        /* O(n) 扫描全部 fd，连接数大时代价明显 */
        for (int fd = 0; fd <= maxfd; ++fd) {
            if (fd == lfd || !FD_ISSET(fd, &rset)) continue;
            char buf[BUF_SIZE];
            ssize_t r = read(fd, buf, sizeof(buf));
            if (r <= 0) { close(fd); FD_CLR(fd, &allset); continue; }
            ssize_t s = 0;
            while (s < r) { ssize_t w = write(fd, buf + s, (size_t)(r - s)); if (w <= 0) break; s += w; }
        }
    }
    close(lfd);
    return 0;
}
