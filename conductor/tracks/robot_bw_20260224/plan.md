# Implementation Plan - Robot B&W SSTV Modes

## Phase 1: Preparation and Constants [checkpoint: 5fd096a]
- [x] Task: Create `src/robot_bw_modes.h` with timings and VIS codes for rb8, rb12, rb24, and rb36.
- [x] Task: Update `tests/test_timings.c` to include assertions for the new Robot B&W constants.
- [x] Task: Conductor - User Manual Verification 'Phase 1: Preparation and Constants' (Protocol in workflow.md)

## Phase 2: Core Implementation [checkpoint: 8a633f6]
- [x] Task: Update `src/main.c` to support "rb" mode parsing and the new `SYSTEM_ROBOT_BW` system.
- [x] Task: Implement the Robot B&W scan-line logic (Sync -> Porch -> Y Scan) in the encoding loop.
- [x] Task: Verify that `generate_vis_header` correctly handles the B&W VIS codes.
- [x] Task: Conductor - User Manual Verification 'Phase 2: Core Implementation' (Protocol in workflow.md)

## Phase 3: Integration and Testing [checkpoint: 5921f43]
- [x] Task: Update `Makefile` `generate-tests` target to include Robot B&W modes.
- [x] Task: Run `make generate-tests` and verify all modes pass encoding.
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Integration and Testing' (Protocol in workflow.md)

## Phase 4: Documentation [checkpoint: ]
- [ ] Task: Update `docs/supported.md` with implementation status for Robot B&W modes.
- [ ] Task: Update `README.md` with usage examples for B&W modes.
- [ ] Task: Conductor - User Manual Verification 'Phase 4: Documentation' (Protocol in workflow.md)
