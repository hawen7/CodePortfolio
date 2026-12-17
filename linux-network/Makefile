CC      = gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2 -D_GNU_SOURCE -Iinclude
LIBS    := -lpthread
BIN     := epoll_echo_server select_echo_server tcp_client file_io_demo

.PHONY: all clean
all: $(BIN)

epoll_echo_server: src/epoll_echo_server.c
	$(CC) $(CFLAGS) $< -o $@ $(LIBS)
select_echo_server: src/select_echo_server.c
	$(CC) $(CFLAGS) $< -o $@ $(LIBS)
tcp_client: src/tcp_client.c
	$(CC) $(CFLAGS) $< -o $@ $(LIBS)
file_io_demo: src/file_io_demo.c src/thread_pool.c
	$(CC) $(CFLAGS) $^ -o $@ $(LIBS)

clean:
	rm -f $(BIN) *.o
