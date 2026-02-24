# Implementation Plan - PD SSTV Modes

## Phase 1: Constants and Utilities [checkpoint: ]
- [ ] Task: Create `src/pd_modes.h` with timings and VIS codes for all 6 PD modes.
- [ ] Task: Update `tests/test_timings.c` to verify PD timing constants.
- [ ] Task: Conductor - User Manual Verification 'Phase 1: Constants and Utilities' (Protocol in workflow.md)

## Phase 2: Encoder Logic Implementation [checkpoint: ]
- [ ] Task: Update `src/main.c` to support the PD scanline structure (Sync -> Gap -> Y1 -> Cr -> Cb -> Y2).
- [ ] Task: Refactor the main loop to process image lines in pairs for PD modes.
- [ ] Task: Integrate 4:2:0 chroma averaging for PD modes.
- [ ] Task: Verify VIS header generation for PD codes in `tests/test_vis.c`.
- [ ] Task: Conductor - User Manual Verification 'Phase 2: Encoder Logic Implementation' (Protocol in workflow.md)

## Phase 3: Integration and Build System [checkpoint: ]
- [ ] Task: Update `sstv_encode` CLI to support the new PD mode flags.
- [ ] Task: Update `Makefile` `generate-tests` target to include all PD modes.
- [ ] Task: Run `make generate-tests` and verify all modes (Martin, Scottie, Robot, PD) pass.
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Integration and Build System' (Protocol in workflow.md)

## Phase 4: Documentation [checkpoint: ]
- [ ] Task: Update `docs/supported.md` with implementation status for PD modes.
- [ ] Task: Update `README.md` with PD usage examples.
- [ ] Task: Conductor - User Manual Verification 'Phase 4: Documentation' (Protocol in workflow.md)
