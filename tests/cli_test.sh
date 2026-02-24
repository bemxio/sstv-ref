#!/bin/bash
set -e

echo "Running CLI integration tests..."

# Ensure binary is built
make sstv_encode

# Run encoder
./sstv_encode inputs/test_320x256.ppm tests/output.wav

# Check if output exists
if [ ! -f tests/output.wav ]; then
    echo "FAILED: output.wav not found"
    exit 1
fi

# Check file size (Martin M1 should be ~10MB)
FILESIZE=$(stat -c%s "tests/output.wav")
if [ "$FILESIZE" -lt 10000000 ]; then
    echo "FAILED: output.wav is too small ($FILESIZE bytes)"
    exit 1
fi

echo "CLI integration tests PASSED"
rm tests/output.wav
