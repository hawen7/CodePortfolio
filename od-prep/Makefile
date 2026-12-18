# 注意：make 内建 CC=cc，用 ?= 无法覆盖，MinGW 下必须用 = 显式指定
CC      = gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
SRC     := src/od_util.c
TEMPLATES := sliding_window interval_merge grid_bfs dp_knapsack binary_answer \
             string_basics hash_count multi_sort simulation stack_monotonic two_pointers
TESTS   := build/test_od_util $(addprefix build/,$(TEMPLATES))

.PHONY: all test clean
all: test

build:
	mkdir -p build

build/test_od_util: tests/test_od_util.c $(SRC) include/od_util.h | build
	$(CC) $(CFLAGS) $< $(SRC) -o $@

# 所有模板统一链接工具库；用不到 od_util 的模板链接它也无害（无 main 冲突）
build/%: templates/%.c $(SRC) include/od_util.h | build
	$(CC) $(CFLAGS) $< $(SRC) -o $@

test: $(TESTS)
	@for t in $(TESTS); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "od-prep: all tests passed"

clean:
	rm -rf build
