# C Final Project

Our C Final Project

## Building

To build this project, you will need `cmake`, `make`, and either
`clang >= 16.0.0` or `gcc >= 14.0.0`.

To build, run

```
make
```

> [!NOTE]
> Additionally, the university specification test-suite requires python and
> associated packages (listed in `vendor/armv8_testsuite/requirements.txt`), which
> need to be installed system-wide or through `venv`.

Guides for installing dependencies are below:

### If you use Nix

Run `nix develop` or use [`nix-direnv`](https://github.com/nix-community/nix-direnv). Everything will be installed for you, no
mess, no fuss!

### Anyone else

uh oh...

## Running tests

Running all tests requires python and `venv` (so we can run the university
spec test-suite). See [Building](#Building).

To run all tests, run `make test`.

## TODO

- [ ] valgrind on tests
