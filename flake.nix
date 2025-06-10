{
    # Flake inputs
    inputs = {
        nixpkgs.url = "github:NixOS/nixpkgs/release-25.05"; # Latest stable Nixpkgs
        flake-utils.url = "github:numtide/flake-utils";
    };

    # Flake outputs
    # Development environment output
    outputs = {
        nixpkgs,
        flake-utils,
        ...
    }:
        flake-utils.lib.eachDefaultSystem (system: let
            pkgs = import nixpkgs {inherit system;};
            pythonPkg = pkgs.python312Packages;
        in {
            devShells.default = pkgs.mkShell {
                # Standard packages needed for proj. development
                packages = with pkgs; [
                    llvmPackages_20.clang
                    llvmPackages_20.clang-tools
                    git
                    cmake

                    pythonPkg.python
                    pythonPkg.venvShellHook
                ];

                # VirtualEnv things needed for test suite
                venvDir = "./.venv";
                postVenvCreation = ''
                    pip install -r ./vendor/armv8_testsuite/requirements.txt
                '';
            };
        });
}
