#!/bin/sh
# Simulated typing tests, built with QMK's own test rig: tests/run.sh
set -eu

tests="$(cd "$(dirname "$0")" && pwd)"
qmk_home="$(qmk env QMK_HOME)"

# ROOTDIR keeps QMK from cutting the leading slash off TEST_PATH
make -j "$(nproc)" -r -R -C "$qmk_home" -f builddefs/build_test.mk SILENT=false \
    ROOTDIR="$qmk_home" \
    TEST=beryl TEST_OUTPUT=beryl FULL_TESTS=beryl \
    TEST_PATH="$tests/beryl"

"$qmk_home/.build/test/beryl.elf" "$@"
