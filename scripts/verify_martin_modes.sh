#!/bin/bash
set -e
echo "Verifying Martin modes encoding..."

MODES=("m1" "m2" "m3" "m4")
IMAGES=("test_320x256.ppm" "test_320x256.ppm" "test_320x128.ppm" "test_320x128.ppm")

for i in "${!MODES[@]}"; do
    MODE=${MODES[$i]}
    IMG=${IMAGES[$i]}
    echo "Encoding $MODE..."
    ./sstv_encode --mode $MODE inputs/$IMG test_$MODE.wav
    if [ -f test_$MODE.wav ]; then
        echo "  $MODE encoded successfully."
        rm test_$MODE.wav
    else
        echo "  $MODE encoding FAILED."
        exit 1
    fi
done

echo "All Martin modes generated successfully."
