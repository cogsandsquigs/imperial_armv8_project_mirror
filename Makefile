# Set shell
SHELL := $(shell which bash)

CC := clang
CFLAGS := -Wextra -Wpedantic -Wshadow -Wformat=2 -Wconversion -g -std=c23 -O0 -fstack-protector-all
LD := $(CC)
LFLAGS := -lc -lm -O0 -fstack-protector-all

BUILD_DIR := build
SRC_DIR := src

default: build

# Inclusions of other makefiles
include Makefiles/*

# Specify targets that don't map to files
.PHONY: build clean test test-emu test-asm test-server lint compiledb init source

build: $(BUILD_DIR)/emulate/emulate $(BUILD_DIR)/assemble/assemble $(BUILD_DIR)/sudoku/sudoku

clean:
	@rm -rf $(BUILD_DIR)

test: test-emu test-asm

test-emu: $(BUILD_DIR)/emulate/emulate
	@bash ./spec_suite.sh emulate

test-asm: $(BUILD_DIR)/assemble/assemble
	@bash ./spec_suite.sh assemble

test-server:
	@cd ./vendor/armv8_testsuite && \
		./run -s
  
lint: compiledb
	@clang-tidy $(CFLAGS) $(SRC_DIR)/**/*.c

compiledb:
	@bear -- $(MAKE) $(MAKEFLAGS) build

init:
	bash ./init.sh

source:
	bash ./init.sh source
