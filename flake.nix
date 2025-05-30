{
    # Flake inputs
    inputs = {
        nixpkgs.url = "github:NixOS/nixpkgs"; # Latest stable Nixpkgs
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
        in {
            devShells.default = pkgs.mkShell {
                packages = with pkgs; [
                    # Compiler
                    llvmPackages_20.clang

                    # Utilities
                    llvmPackages_20.clang-tools
                    bear
                    git
                    cmake

                    # Libraries
                    unity-test
                ];

                shellHook = ''
                    export CPATH="${pkgs.unity-test}/include";
                '';
            };
        });
}
