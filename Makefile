default: build

.PHONY: clean build

clean:
	rm -rf .cache build 
	mkdir -p build
	cd build && cmake ../

# Make this all execute in a single shell so that we can carry over `cd build` for many cmds.
.ONESHELL:
build:
	mkdir -p build
	cd build
	cmake ../
	cmake --build .
