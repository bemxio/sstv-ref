# Implementation Plan - Robot Color Decoder Fixes

## Phase 1: Baseline and Reproduction [checkpoint: ]
- [ ] Task: Generate reference PNGs from `tests/output/r36.wav` and `r72.wav` using the external `sstv` tool.
- [ ] Task: Generate baseline PPMs from the same WAVs using current `sstv_decode`.
- [ ] Task: Document specific sample offsets where components currently deviate from reference timings.
- [ ] Task: Conductor - User Manual Verification 'Phase 1: Baseline and Reproduction' (Protocol in workflow.md)

## Phase 2: Timing Refactoring [checkpoint: ]
- [ ] Task: Audit `decode_robot_color` logic in `src/sstv_decode.c` for sample-to-ms conversion errors.
- [ ] Task: Refactor scanline loop to use exact integer sample increments for component boundaries.
- [ ] Task: Verify the sub-component sequence (Sync -> Porch -> Y -> Sep -> Cr/Cb) matches the encoder's implementation in `src/main.c`.
- [ ] Task: Conductor - User Manual Verification 'Phase 2: Timing Refactoring' (Protocol in workflow.md)

## Phase 3: Alignment and Calibration [checkpoint: ]
- [ ] Task: Implement a fine-tuning mechanism for the 1200Hz -> 1500Hz sync edge detection to ensure consistent line starts.
- [ ] Task: Calibrate the chroma subsampling upscaling (4:2:0 and 4:2:2) to prevent registration "shadows".
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Alignment and Calibration' (Protocol in workflow.md)

## Phase 4: Final Validation [checkpoint: ]
- [ ] Task: Run full `make generate-tests` and visually compare all Robot outputs against reference PNGs.
- [ ] Task: Verify no regressions in Martin or Scottie modes.
- [ ] Task: Conductor - User Manual Verification 'Phase 4: Final Validation' (Protocol in workflow.md)
