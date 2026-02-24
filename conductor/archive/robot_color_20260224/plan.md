# Implementation Plan - Robot Color SSTV Modes

## Phase 1: Utilities and Constants [checkpoint: 65aa2b2]
- [x] Task: Create `src/robot_modes.h` with timings, VIS codes, and subsampling types for Robot 12, 24, 36, and 72.
- [x] Task: Implement `rgb_to_ycrcb` conversion logic in a new `src/color.c` (or similar utility).
- [x] Task: Update `tests/test_timings.c` to verify Robot timing constants.
- [x] Task: Conductor - User Manual Verification 'Phase 1: Utilities and Constants' (Protocol in workflow.md)

## Phase 2: Core Implementation [checkpoint: 65aa2b2]
- [x] Task: Refactor `src/main.c` to support YCrCb-based encoding and different subsampling modes.
- [x] Task: Implement the Robot scan-line sequence (Y, Cr, Cb) with appropriate porches and separators.
- [x] Task: Implement 4:2:0 chroma averaging logic (buffer current and next line).
- [x] Task: Verify VIS header generation for Robot codes in `tests/test_vis.c`.
- [x] Task: Conductor - User Manual Verification 'Phase 2: Core Implementation' (Protocol in workflow.md)

## Phase 3: Integration and Makefile Update [checkpoint: 65aa2b2]
- [x] Task: Update `sstv_encode` CLI to support Robot mode flags.
- [x] Task: Update `Makefile` `generate-tests` target to include Robot color modes.
- [x] Task: Run `make generate-tests` and verify all modes pass.
- [x] Task: Conductor - User Manual Verification 'Phase 3: Integration and Makefile Update' (Protocol in workflow.md)

## Phase 4: Documentation [checkpoint: a307431]
- [x] Task: Update `docs/supported.md` with implementation status for Robot modes.
- [x] Task: Update `README.md` with Robot usage examples.
- [x] Task: Conductor - User Manual Verification 'Phase 4: Documentation' (Protocol in workflow.md)
