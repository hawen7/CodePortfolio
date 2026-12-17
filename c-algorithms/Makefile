CC      = gcc
AR      = ar
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:.c=.o)
TESTS   := tests/test_ring_buffer.exe tests/test_crc.exe tests/test_sort.exe

.PHONY: all test clean
all: libcport.a

libcport.a: $(OBJ)
	$(AR) rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.exe: tests/%.c libcport.a
	$(CC) $(CFLAGS) $< libcport.a -o $@

test: $(TESTS)
	@for t in $(TESTS); do echo "--- $$t"; ./$$t || exit 1; done
	@echo "all tests passed"

clean:
	rm -f $(OBJ) libcport.a $(TESTS)
