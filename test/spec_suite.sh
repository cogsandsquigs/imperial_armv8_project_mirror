#!/bin/bash

# Hack to get the script CWD
# See: https://stackoverflow.com/a/246128
SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd );
PROJECT_ROOT=$( cd -- "$SCRIPT_DIR/../" &> /dev/null && pwd );

# Temporary directory to store log files and such
RESULTS_FILE=$(mktemp -d)/results.txt;

# Switch to the test-suite directory
cd $PROJECT_ROOT/vendor/armv8_testsuite;

mkdir -p solution;
cp $PROJECT_ROOT/build/emulate/emulate solution/emulate;
cp $PROJECT_ROOT/build/assemble/assemble solution/assemble;

# WARN: This syntax only works for Bash 4.0 and above!
if [ "$1" == "emulate" ]; then
    python3 -m armv8suite.run_cli -E -p -f -o $RESULTS_FILE;
elif [ "$1" == "assemble" ]; then
    python3 -m armv8suite.run_cli -A -p -f -o $RESULTS_FILE;
fi

# WARN: This will break the server implementation!
# NOTE: The .gitignore for the test-suite directory is set up to ignore the
# outputs that would've gotten cleaned.
# make clean > /dev/null 2>&1;

# The exit status is 0 (true) if the name was found, 1 (false) if not.
# Weirdly, CTest only errors if the exit status is -1.
# SO: We check the results file for the presence of "FAILED" or "INCORRECT". If
# they are present, we return -1 to indicate failure. Otherwise, we return 0.
if grep -Fq -e "FAILED" -e "INCORRECT" $RESULTS_FILE; then
    exit -1;
else
    exit 0;
fi
