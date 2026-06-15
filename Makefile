V=1
SOURCE_DIR=src
BUILD_DIR=build
include $(N64_INST)/include/n64.mk

CFLAGS += -Wall -Werror -DN64_NOinspector -I$(SOURCE_DIR) -I$(SOURCE_DIR)/include
LDFLAGS += -T$(SOURCE_DIR)/../game.ld

all: hello.z64
.PHONY: all

OBJS = $(BUILD_DIR)/engine/n64_engine.o \
 $(BUILD_DIR)/engine/n64_timer.o \
 $(BUILD_DIR)/main.o

hello.z64: N64_ROM_TITLE="MyGameN64"

$(BUILD_DIR)/hello.elf: $(OBJS)

clean:
	rm -f $(BUILD_DIR)/* *.z64
.PHONY: clean

-include $(wildcard $(BUILD_DIR)/*.d)