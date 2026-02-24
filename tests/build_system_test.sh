#!/bin/bash
set -e

echo "Running build system tests..."

# Test 1: Makefile exists
if [ ! -f Makefile ]; then
    echo "FAILED: Makefile not found"
    exit 1
fi

# Test 2: make compiles the project
echo "Running make..."
make

# Test 3: Binary exists
if [ ! -f sstv_encode ]; then
    echo "FAILED: sstv_encode binary not found"
    exit 1
fi

# Test 4: make clean removes the binary
echo "Running make clean..."
make clean
if [ -f sstv_encode ]; then
    echo "FAILED: make clean did not remove sstv_encode binary"
    exit 1
fi

echo "Build system tests PASSED"
