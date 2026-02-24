#!/bin/bash
set -e

echo "Running end-to-end sample rate tests..."

mkdir -p tests/output

# 1. Default (11025)
./sstv_encode --mode m1 inputs/test_320x256.ppm tests/output/default.wav
if ! file tests/output/default.wav | grep -q "11025 Hz"; then
    echo "Default sample rate failed: expected 11025"
    file tests/output/default.wav
    exit 1
fi
echo "Default sample rate (11025) verified."

# 2. Custom (44100)
./sstv_encode -s 44100 --mode m1 inputs/test_320x256.ppm tests/output/high.wav
if ! file tests/output/high.wav | grep -q "44100 Hz"; then
    echo "Custom sample rate failed: expected 44100"
    file tests/output/high.wav
    exit 1
fi
echo "Custom sample rate (44100) verified."

# 3. Low (8000)
./sstv_encode -s 8000 --mode m1 inputs/test_320x256.ppm tests/output/low.wav
if ! file tests/output/low.wav | grep -q "8000 Hz"; then
    echo "Low sample rate failed: expected 8000"
    file tests/output/low.wav
    exit 1
fi
echo "Low sample rate (8000) verified."

echo "All end-to-end sample rate tests PASSED."
rm tests/output/default.wav tests/output/high.wav tests/output/low.wav
