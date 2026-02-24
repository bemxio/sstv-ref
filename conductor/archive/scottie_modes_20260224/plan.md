# Implementation Plan - Scottie SSTV Modes

## Phase 1: Constants and Refactoring [checkpoint: 94bde53]
- [x] Task: Create `src/scottie_modes.h` with timings and VIS codes for S1, S2, S3, and S4.
- [x] Task: Update `tests/test_timings.c` to verify Scottie timing constants.
- [x] Task: Conductor - User Manual Verification 'Phase 1: Constants and Refactoring' (Protocol in workflow.md)

## Phase 2: Core Implementation [checkpoint: 96bd54b]
- [x] Task: Update `src/main.c` to parse Scottie modes and use the Scottie scan-line sequence.
- [x] Task: Refactor the encoding loop in `main.c` to handle different scan-line sequences (Martin vs. Scottie).
- [x] Task: Verify VIS header generation for Scottie codes in `tests/test_vis.c`.
- [x] Task: Conductor - User Manual Verification 'Phase 2: Core Implementation' (Protocol in workflow.md)

## Phase 3: Integration and Makefile Update [checkpoint: 87ce6cf]
- [x] Task: Update `Makefile` `generate-tests` target to include Scottie S1, S2, S3, and S4.
- [x] Task: Run `make generate-tests` and verify all modes (Martin and Scottie) pass.
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Integration and Makefile Update' (Protocol in workflow.md)

## Phase 4: Documentation [checkpoint: ]
- [ ] Task: Update `docs/supported.md` with correct resolutions and implementation status.
- [ ] Task: Update `docs/sstv_modes.json` with 320-pixel width for Scottie modes.
- [ ] Task: Update `README.md` with Scottie usage examples.
- [ ] Task: Conductor - User Manual Verification 'Phase 4: Documentation' (Protocol in workflow.md)
