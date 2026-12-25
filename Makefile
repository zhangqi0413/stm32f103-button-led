CC ?= arm-none-eabi-gcc
OBJCOPY ?= arm-none-eabi-objcopy
SIZE ?= arm-none-eabi-size

CFLAGS = -mcpu=cortex-m3 -mthumb -Os -g -ffreestanding -fno-common -Wall -Wextra -std=c11 -Isrc
LDFLAGS = -nostdlib -nostartfiles -Wl,-T,linker/stm32f103c8.ld -Wl,--gc-sections -Wl,-Map,build/firmware.map
SRC = src/main.c src/startup.c

all: build/firmware.elf build/firmware.bin

build/firmware.elf: $(SRC) src/stm32f103.h linker/stm32f103c8.ld
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $@

build/firmware.bin: build/firmware.elf
	$(OBJCOPY) -O binary $< $@

size: build/firmware.elf
	$(SIZE) $<

clean:
	rm -rf build

.PHONY: all size clean
