HOSTCC  = gcc
CC      = arm-none-eabi-gcc
INCS    := -Ibsp/inc -Iapp -I../c-algorithms/include
CFLAGS  := -std=c11 -Wall -Wextra -O2 -mcpu=cortex-m4 -mthumb $(INCS)
HOSTFL  := -std=c11 -Wall -Wextra -fsyntax-only $(INCS)
SRCS    := $(wildcard bsp/src/*.c) $(wildcard app/*.c)

.PHONY: check all clean
check:
	@for f in $(SRCS); do echo "check $$f"; $(HOSTCC) $(HOSTFL) $$f || exit 1; done
	@echo "syntax check passed"

all: firmware.elf
firmware.elf: $(SRCS)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -f firmware.elf firmware.hex
