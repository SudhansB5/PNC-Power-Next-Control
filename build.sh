#!/bin/bash
set -e
# PnC OS Build Script (fixed)

# 1. Assemble bootloader as raw binary (NOT elf)
nasm -f bin src/boot.asm -o bin/boot.bin

# 2. Assemble kernel entry stub
nasm -f elf32 src/kernel_entry.asm -o bin/kernel_entry.o

# 3. Compile kernel
gcc -m32 -ffreestanding -fno-pie -c src/kernel.c -o bin/kernel.o -O0 -Wall -Wextra

# 4. Link kernel (entry + kernel.o) using linker script
ld -m elf_i386 -T linker/linker.ld -o bin/kernel.elf bin/kernel_entry.o bin/kernel.o

# 5. Convert ELF to raw binary
objcopy -O binary bin/kernel.elf bin/kernel.bin

# 6. Combine bootloader + kernel into single disk image
cat bin/boot.bin bin/kernel.bin > bin/os-image.bin

# 7. Pad image so it's at least 20 sectors (10240 bytes) - bootloader reads 15 sectors after boot sector
truncate -s 10240 bin/os-image.bin

# 7. Run
qemu-system-i386 -drive format=raw,file=bin/os-image.bin
