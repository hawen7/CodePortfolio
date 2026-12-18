# 注意：make 内建 CC=cc，?= 覆盖不了，MinGW 下必须 = 显式指定
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC     = $(wildcard src/*.c)
TESTS   = $(patsubst src/%.c,build/%,$(SRC))

.PHONY: all test clean
all: test

build:
	mkdir -p build

build/%: src/%.c | build
	$(CC) $(CFLAGS) $< -o $@

# 已完成题目的自测：保持全绿，不包含未完成的练习骨架
test: $(TESTS)
	@for t in $(TESTS); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "leetcode: all checks passed"

clean:
	rm -rf build
