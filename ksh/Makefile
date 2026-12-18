CC      := $(shell command -v x86_64-elf-gcc 2>/dev/null || echo gcc)
AS      := $(shell command -v x86_64-elf-as  2>/dev/null || echo as)
LD      := $(shell command -v x86_64-elf-ld  2>/dev/null || echo ld)

TARGET  := ksh
LDSCRIPT := linker.ld

CFLAGS  := -ffreestanding -fno-stack-protector -fno-pic -mno-red-zone \
           -Wall -Wextra -Iinclude
ASFLAGS :=

ifeq ($(notdir $(CC)),gcc)
    CFLAGS  += -m64
    ASFLAGS += --64
endif

LDFLAGS := -nostdlib -T $(LDSCRIPT)

SRC_C   := src/main.c
SRC_S   := src/runtime/entry.s

OBJ_C   := $(patsubst src/%.c,build/%.o,$(SRC_C))
OBJ_S   := $(patsubst src/%.s,build/%.o,$(SRC_S))
OBJS    := $(OBJ_S) $(OBJ_C)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS) $(LDSCRIPT)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

build/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

build/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf build $(TARGET)