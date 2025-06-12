#!/bin/bash

# Hack to get the script CWD
# See: https://stackoverflow.com/a/246128
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd );
PROJECT_ROOT=$SCRIPT_DIR;

# WARN: This syntax only works for Bash 4.0 and above!
if [ "$1" == "source" ]; then
    source ./.venv/bin/activate
else
    git submodule update --init --recursive
    # Install deps for armv8_testsuite
    python3 -m venv .venv
    source ./.venv/bin/activate
    pip3 install -r ./vendor/armv8_testsuite/requirements.txt
fi




