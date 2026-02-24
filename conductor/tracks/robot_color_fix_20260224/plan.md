# Implementation Plan - Robot Color Decoder Fixes

## Phase 1: Baseline and Reproduction [checkpoint: 437aa88]
- [x] Task: Generate reference PNGs from `tests/output/r36.wav` and `r72.wav` using the external `sstv` tool. 437aa88
- [x] Task: Generate baseline PPMs from the same WAVs using current `sstv_decode`. 437aa88
- [x] Task: Document specific sample offsets where components currently deviate from reference timings. 437aa88
- [x] Task: Conductor - User Manual Verification 'Phase 1: Baseline and Reproduction' (Protocol in workflow.md) 437aa88

## Phase 2: Timing Refactoring [checkpoint: 97ddea0]
- [x] Task: Audit `decode_robot_color` logic in `src/sstv_decode.c` for sample-to-ms conversion errors. 97ddea0
- [x] Task: Refactor scanline loop to use exact integer sample increments for component boundaries. 97ddea0
- [x] Task: Verify the sub-component sequence (Sync -> Porch -> Y -> Sep -> Cr/Cb) matches the encoder's implementation in `src/main.c`. 97ddea0
- [x] Task: Conductor - User Manual Verification 'Phase 2: Timing Refactoring' (Protocol in workflow.md) 97ddea0

## Phase 3: Alignment and Calibration [checkpoint: 97ddea0]
- [x] Task: Implement a fine-tuning mechanism for the 1200Hz -> 1500Hz sync edge detection to ensure consistent line starts. 97ddea0
- [x] Task: Calibrate the chroma subsampling upscaling (4:2:0 and 4:2:2) to prevent registration "shadows". 97ddea0
- [x] Task: Conductor - User Manual Verification 'Phase 3: Alignment and Calibration' (Protocol in workflow.md) 97ddea0

## Phase 4: Final Validation [checkpoint: 97ddea0]
- [x] Task: Run full `make generate-tests` and visually compare all Robot outputs against reference PNGs. 97ddea0
- [x] Task: Verify no regressions in Martin or Scottie modes. 97ddea0
- [x] Task: Conductor - User Manual Verification 'Phase 4: Final Validation' (Protocol in workflow.md) 97ddea0
