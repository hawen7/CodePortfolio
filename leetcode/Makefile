# 注意：make 内建 CC=cc，?= 覆盖不了，MinGW 下必须 = 显式指定
CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Wpedantic -O2
SRC     = $(wildcard src/*.c)
TESTS   = $(patsubst src/%.c,build/%,$(SRC))
PRACTICE = $(patsubst practice/%.c,build/practice_%,$(wildcard practice/*.c))

.PHONY: all test practice clean
all: test

build:
	mkdir -p build

build/%: src/%.c | build
	$(CC) $(CFLAGS) $< -o $@

# 已完成题目的自测：保持全绿，不包含未完成的练习骨架
test: $(TESTS)
	@for t in $(TESTS); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "leetcode: all checks passed"

# 当前练习题：填完函数体后跑它验证；未填完时故意失败
build/practice_%: practice/%.c | build
	$(CC) $(CFLAGS) $< -o $@

practice: $(PRACTICE)
	@for t in $(PRACTICE); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "practice: all tests passed"

clean:
	rm -rf build
