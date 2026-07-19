CC=gcc
LD=ld
CFLAGS = -m32 -ffreestanding -o2 -Wall -Wextra
LDFLAGS = -m elf_i386 -T linker/linker.ld
SRC_DIR = src
BIN_DIR = bin
SOURCES = $(SRC_DIR)/kernel.c
OBJECTS = $(BIN_DIR)/kernel.o
all : $(BIN_DIR)/kernel.elf
$(BIN_DIR)/kernel.elf: $(OBJECTS)
	$(LD) $(LDFLAGS) -o $@ $^
$(BIN_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f	$(BIN_DIR)/*.o $(BIN_DIR)/*.elf
