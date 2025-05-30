FMT := clang-format
FMT_FLAGS ?= --style=file
LINT := clang-tidy

SOURCES := $(shell find . "(" -name "*.c" -o -name "*.h" ")" -a -not -path "./build/*" -not -path "./vendor/*") 

default: build

.PHONY: clean build format format_test lint compiledb init_cmake test

#Make this all execute in a single shell so that we can carry over `cd build` for many cmds.
.ONESHELL:
build:
	cmake --build build

test: 
	echo "No tests defined! TODO: Tests!"

format: init_cmake
	$(FMT) $(FMT_FLAGS) -i $(SOURCES)

format_test: init_cmake
	$(FMT) $(FMT_FLAGS) --dry-run -Werror $(SOURCES)

lint: compiledb
	$(LINT) $(SOURCES)

clean:
	rm -rf .cache build
	$(MAKE) $(MAKEFLAGS) compiledb 

compiledb: init_cmake 
	cp build/compile_commands.json .

init_cmake: 
	cmake -S . -B build
