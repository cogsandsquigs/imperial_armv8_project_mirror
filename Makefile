CC ?= clang 
CFLAGS ?= -Wall -Wextra -Wpedantic -g -std=gnu23
LD := $(CC)
LFLAGS := -lc

BUILD_DIR := build
SRC_DIR := src

default: build

# Inclusions of other makefiles
include Makefiles/*

# Specify targets that don't map to files
.PHONY: build clean

build: $(BUILD_DIR)/emulate/emulate $(BUILD_DIR)/assemble/assemble

clean:
	rm -rf $(BUILD_DIR)
