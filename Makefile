CC ?= clang 
CFLAGS ?= -Wall -Wextra -Wpedantic -O0 -g -std=c23
LD := $(CC)
LFLAGS := $(CFLAGS)

BUILD_DIR := build
SRC_DIR := src

default: build

# Inclusions of other makefiles
include Makefiles/*

# Specify targets that don't map to files
.PHONY: build clean

build: $(BUILD_DIR)/emulate/emulate 

clean:
	rm -rf $(BUILD_DIR)
