#!/bin/sh

# Temporary directory to store log files and such
TMP_DIR=$(mktemp -d)

# Switch to the test-suite directory
cd ../../vendor/armv8_testsuite

mkdir -p solution
cp ../../build/emulate solution/emulate

python3 -m armv8suite.run_cli -E -p -f

cat "./test/actual_results/general"

# make clean


echo "Done!"
