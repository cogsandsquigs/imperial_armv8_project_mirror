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
            pythonPkgs = pkgs.python312Packages;
            llvmPkgs = pkgs.llvmPackages_20;
        in {
            devShells.default = pkgs.mkShell {
                # Standard packages needed for proj. development
                packages = with pkgs; [
                    ########################
                    # PROJECT DEPENDENCIES #
                    ########################

                    llvmPkgs.clang # Compiler!
                    llvmPkgs.clang-tools # Tools, e.g. clang-format
                    bear # Creating compilation database
                    git # Obv.
                    cmake # Build system
                    valgrind

                    ###########################
                    # TEST SUITE DEPENDENCIES #
                    ###########################

                    pythonPkgs.python # Python version
                    pythonPkgs.venvShellHook # venv shell hook
                ];

                # VirtualEnv things needed for test suite
                venvDir = "./.venv";
                postVenvCreation = ''
                    pip install -r ./vendor/armv8_testsuite/requirements.txt
                '';
            };
        });
}
