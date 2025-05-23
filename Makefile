SRC_DIR ?= src
BUILD_DIR ?= build
OUT_DIR ?= build/debug
CC := clang
LD := clang
FMT := clang-format
LINT := clang-tidy
DBG ?= lldb
CFLAGS := -Wall -Wpedantic -Wextra -Werror -O0 --std=c23 -g -I$(SRC_DIR)/common/include
LFLAGS := $(CFLAGS)
FFLAGS ?= --style=file
COMPONENTS ?= common assemble emulate
COMPONENT_MKS := $(foreach component, $(COMPONENTS), $(SRC_DIR)/$(component)/$(component).mk)

.PHONY: clean test build lint default compiledb

default: build

include $(COMPONENT_MKS)

clean:
	rm -rf $(OUT_DIR) $(BUILD_DIR)

test: test_asm test_emu

format:
	$(FMT) $(FFLAGS) -i $(shell find . -name "*.c") $(shell find . -name *.h)

lint: compiledb
	# clang-tidy likes compiledb to exist
	$(FMT) $(FFLAGS) --dry-run -Werror $(shell find . -name "*.c") $(shell find . -name "*.h")
	$(LINT) $(shell find . -name "*.c") $(shell find . -name "*.h")

build: build_asm build_emu

compiledb: clean
	bear -- $(MAKE) $(MAKEFLAGS)
