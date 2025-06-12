# Set shell
SHELL := $(shell which bash)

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
.PHONY: build clean test test-emu test-asm test-server lint compiledb init source

build: $(BUILD_DIR)/emulate/emulate $(BUILD_DIR)/assemble/assemble 

clean:
	@rm -rf $(BUILD_DIR)
	@rm -rf .venv

test: test-emu test-asm

test-emu: $(BUILD_DIR)/emulate/emulate
	@bash ./test/spec_suite.sh emulate

test-asm: $(BUILD_DIR)/assemble/assemble
	@bash ./test/spec_suite.sh assemble

test-server:
	@cd ./vendor/armv8_testsuite && \
		./run -s
  
lint: compiledb
	@clang-tidy $(CFLAGS) $(SRC_DIR)/**/*.c

compiledb:
	@bear -- $(MAKE) $(MAKEFLAGS) build

init: 
	git submodule update --init --recursive
	# Install deps for armv8_testsuite
	python3 -m venv .venv
	source ./.venv/bin/activate
	pip3 install -r ./vendor/armv8_testsuite/requirements.txt

source:
	source ./.venv/bin/activate
