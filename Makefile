FMT := clang-format
FMT_FLAGS ?= --style=file
LINT := clang-tidy

SOURCES := $(shell find . "(" -name "*.c" -o -name "*.h" ")" -a -not -path "./build/*" -not -path "./vendor/*") 

default: build

.PHONY: clean build format format-test lint compiledb init test test-suite-emu test-suite-asm test-suite-server run-emu run-asm source

#Make this all execute in a single shell so that we can carry over `cd build` for many cmds.
.ONESHELL:
build:
	cmake --build build

run-emu: build
	./build/emulate

test: build
	cd build && ctest --output-on-failure

test-suite-emu: build
	@./test/spec_suite.sh emulate

test-suite-asm: build
	@./test/spec_suite.sh assemble 

test-suite-server:
	cd ./vendor/armv8_testsuite && \
		./run -s

format: init
	$(FMT) $(FMT_FLAGS) -i $(SOURCES)

format-test: init
	$(FMT) $(FMT_FLAGS) --dry-run -Werror $(SOURCES)

lint: compiledb
	$(LINT) $(SOURCES)

fix: lint
	$(LINT) --fix --fix-errors --fix-notes $(SOURCES)

clean:
	rm -rf .cache build
	$(MAKE) $(MAKEFLAGS) compiledb 

compiledb: init 
	cp build/compile_commands.json .

init: 
	git submodule update --init --recursive
	cmake -S . -B build
	# Install deps for armv8_testsuite
	python3 -m venv .venv
	pip3 install -r ./vendor/armv8_testsuite/requirements.txt
	. ./.venv/bin/activate

source:
	. ./.venv/bin/activate
