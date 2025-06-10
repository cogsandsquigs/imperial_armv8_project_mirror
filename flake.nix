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

                venvDir = "./.venv";
                postVenvCreation = ''
                    pip install -r ./vendor/armv8_testsuite/requirements.txt
                '';

                /*
        shellHook = ''
            venvShellHook

            # Allow the use of wheels.
            SOURCE_DATE_EPOCH=$(date +%s)

            # Setup the virtual environment if it doesn't already exist.
            VENV=.venv
            if test ! -d $VENV; then
              virtualenv $VENV
            fi

            source ./$VENV/bin/activate

            export PYTHONPATH=`pwd`/$VENV/${pythonPkg.python.sitePackages}/:$PYTHONPATH
        '';
        */

                /*
        shellHook = ''
            export PYTHONPATH="${pythonPkg.python.sitePackages}"
            export PATH="${pythonPkg.pip}/bin:$PATH"
            python3 -m venv .venv
            pip3 install -r vendor/armv8_testsuite/requirements.txt
            source ./.venv/bin/activate
        '';
        */
            };
        });
}
