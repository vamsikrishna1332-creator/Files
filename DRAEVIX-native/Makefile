CC ?= clang
LD ?= ld.lld
AS ?= clang
OBJCOPY ?= objcopy
CFLAGS = --target=i386-unknown-elf -m32 -ffreestanding -fno-pic -fno-stack-protector -fno-builtin -nostdlib -O2 -Wall -Wextra
.PHONY: all clean run
all: build/draevix.img
build:
	mkdir -p build
build/boot.o: src/boot.S | build
	$(AS) --target=i386-unknown-elf -c -o $@ $<
build/boot.bin: build/boot.o
	$(LD) -m elf_i386 -Ttext 0x7c00 --oformat binary -o $@ $<
build/kernel.o: src/kernel.c | build
	$(CC) $(CFLAGS) -c -o $@ $<
build/kernel.elf: build/kernel.o
	$(LD) -m elf_i386 -Ttext 0x10000 -e kernel_main -o $@ $<
build/kernel.bin: build/kernel.elf
	$(OBJCOPY) -O binary $< $@
build/draevix.img: build/boot.bin build/kernel.bin
	python3 tools/image.py $^
run: all
	qemu-system-i386 -drive file=build/draevix.img,format=raw,if=ide -m 128M -vga std
clean:
	rm -rf build
