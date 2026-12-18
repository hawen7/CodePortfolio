# 注意：make 内建 CC=cc，用 ?= 无法覆盖，MinGW 下必须用 = 显式指定
CC      = gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
SRC     := src/od_util.c
TEMPLATES := sliding_window interval_merge grid_bfs dp_knapsack binary_answer
TESTS   := build/test_od_util $(addprefix build/,$(TEMPLATES))

.PHONY: all test clean
all: test

build:
	mkdir -p build

build/test_od_util: tests/test_od_util.c $(SRC) include/od_util.h | build
	$(CC) $(CFLAGS) $< $(SRC) -o $@

build/%: templates/%.c | build
	$(CC) $(CFLAGS) $< -o $@

build/grid_bfs: templates/grid_bfs.c $(SRC) include/od_util.h | build
	$(CC) $(CFLAGS) $< $(SRC) -o $@

test: $(TESTS)
	@for t in $(TESTS); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "od-prep: all tests passed"

clean:
	rm -rf build
