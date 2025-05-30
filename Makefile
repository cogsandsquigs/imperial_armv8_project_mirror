FMT := clang-format
FMT_FLAGS ?= --style=file
LINT := clang-tidy

SOURCES := $(shell find . "(" -name "*.c" -o -name "*.h" ")" -a -not -path "./build/*" -not -path "./vendor/*") 

default: build

.PHONY: clean build format format-test lint compiledb init-cmake test

#Make this all execute in a single shell so that we can carry over `cd build` for many cmds.
.ONESHELL:
build:
	cmake --build build

test: build
	cmake -DTESTING=ON --build build
	cd build && ctest --output-on-failure

format: init-cmake
	$(FMT) $(FMT_FLAGS) -i $(SOURCES)

format-test: init-cmake
	$(FMT) $(FMT_FLAGS) --dry-run -Werror $(SOURCES)

lint: compiledb
	$(LINT) $(SOURCES)

fix: lint
	$(LINT) --fix --fix-errors --fix-notes $(SOURCES)

clean:
	rm -rf .cache build
	$(MAKE) $(MAKEFLAGS) compiledb 

compiledb: init-cmake 
	cp build/compile_commands.json .

init-cmake: 
	cmake -S . -B build

