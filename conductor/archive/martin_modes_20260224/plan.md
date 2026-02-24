# Implementation Plan - Martin M2, M3, and M4 Modes

## Phase 1: Refactoring and Constants [checkpoint: 4593a58]
- [x] Task: Create `src/martin_modes.h` and consolidate Martin M1 constants.
- [x] Task: Add timing constants for Martin M2, M3, and M4 to `src/martin_modes.h`.
- [x] Task: Update `tests/test_timings.c` to include assertions for M2, M3, and M4 constants.
- [x] Task: Conductor - User Manual Verification 'Phase 1: Refactoring and Constants' (Protocol in workflow.md)

## Phase 2: CLI Update and Mode Support [checkpoint: 1dd02c7]
- [x] Task: Update `src/main.c` to support `--mode` CLI flag and mode-specific parameters.
- [x] Task: Implement mode-specific timing logic in the main encoding loop using cumulative timing.
- [x] Task: Verify that `generate_vis_header` correctly handles the different Martin VIS codes.
- [x] Task: Conductor - User Manual Verification 'Phase 2: CLI Update and Mode Support' (Protocol in workflow.md)

## Phase 3: Validation and End-to-End Testing [checkpoint: ]
- [x] Task: Create a shell script to generate test WAVs for all Martin modes and verify with `sstv` decoder.
- [x] Task: Update project documentation (`README.md` or `docs/`) to reflect support for all Martin modes.
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Validation and End-to-End Testing' (Protocol in workflow.md)
