SRC_DIR ?= src
BUILD_DIR ?= build
OUT_DIR ?= build/debug
TEST_DIR ?= test
RESULTS_DIR ?= build/results
TESTERS_DIR ?= build/testers
CC := clang
LD := clang
FMT := clang-format
LINT := clang-tidy
DBG ?= lldb
CFLAGS := -Wall -Wpedantic -Wextra -O0 -std=c23 -g -I$(SRC_DIR)/common/include
TESTCFLAGS := -std=c23 -I$(SRC_DIR)/common/include 
LFLAGS := $(CFLAGS)
FFLAGS ?= --style=file
COMPONENTS ?= common assemble emulate
COMPONENT_MKS := $(foreach component, $(COMPONENTS), $(SRC_DIR)/$(component)/$(component).mk)
TEST_MKS := $(foreach component, $(COMPONENTS), $(TEST_DIR)/$(component)/test_$(component).mk)

# LINK_LIBUNITY := $(shell sh -c "if [ -a /usr/lib/libunity.a ]; then echo /usr/lib/libunity.a; else echo -lunity; fi")

.PHONY: clean test build lint default compiledb

default: build

include $(COMPONENT_MKS)

include $(TEST_MKS)

clean:
	rm -rf $(OUT_DIR) $(BUILD_DIR)

format:
	$(FMT) $(FFLAGS) -i $(shell find . -name "*.c") $(shell find . -name *.h)

format_test:
	$(FMT) $(FFLAGS) --dry-run -Werror $(shell find . -name "*.c") $(shell find . -name "*.h")

lint: format_test
	bear --append -- $(MAKE) $(MAKEFLAGS)
	$(LINT) $(shell find . -name "*.c") $(shell find . -name "*.h")

build: build_asm build_emu

compiledb: clean
	bear -- $(MAKE) $(MAKEFLAGS)
	bear --append -- $(MAKE) $(MAKEFLAGS) $(EMU_TEST_TXTS) $(ASM_TEST_TXTS)

$(RESULTS_DIR)/%.txt: $(TESTERS_DIR)/%.elf
	mkdir -p $(shell dirname $@)
	-./$< > $@ 2>&1

test: clean $(EMU_TEST_TXTS) $(ASM_TEST_TXTS)
	@echo "--------------IGNORES--------------"
	@echo "$$(grep -srh ":IGNORE" $(RESULTS_DIR))"
	@echo "--------------FAILURES--------------"
	@echo "$$(grep -srh ":FAIL" $(RESULTS_DIR))"
	@echo "--------------PASSED--------------"
	@echo "$$(grep -srh ":PASS" $(RESULTS_DIR))"
	@test "$$(grep -srh ":FAIL" $(RESULTS_DIR))" = ""
