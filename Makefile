FMT := clang-format
FFLAGS ?= --style=file
LINT := clang-tidy

default: build

.PHONY: clean build format format_test lint compiledb init_cmake test

clean:
	rm -rf .cache build
	$(MAKE) $(MAKEFLAGS) init_cmake

#Make this all execute in a single shell so that we can carry over `cd build` for many cmds.
.ONESHELL:
build:
	cmake --build build

format:
	$(FMT) $(FFLAGS) -i $(shell find . -name "*.c") $(shell find . -name *.h)

format_test:
	$(FMT) $(FFLAGS) --dry-run -Werror $(shell find . -name "*.c") $(shell find . -name "*.h")

lint: format_test
	$(LINT) $(shell find . -name "*.c") $(shell find . -name "*.h")

compiledb: clean build
	cp build/compile_commands.json .

test: 
	echo "No tests defined! TODO: Tests!"

init_cmake: 
	cmake -S. -Bbuild
