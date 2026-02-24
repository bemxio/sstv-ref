# Implementation Plan - Complete Decoder Suite

## Phase 1: Martin Modes (M2, M3, M4) [checkpoint: 6734f00]
- [x] Task: Update `decode_martin` logic to handle M2, M3, and M4 specific timings and resolutions. 6734f00
- [x] Task: Add test cases for Martin M2-M4 to the verification suite. 6734f00
- [x] Task: Conductor - User Manual Verification 'Phase 1: Martin Modes' (Protocol in workflow.md) 6734f00

## Phase 2: Scottie Modes (S1-S4) [checkpoint: 6734f00]
- [x] Task: Create `decode_scottie` function in `src/sstv_decode.c`. 6734f00
- [x] Task: Integrate Scottie S1-S4 into `sstv_decode` main loop and mode detection. 6734f00
- [x] Task: Add test cases for Scottie S1-S4 to the verification suite. 6734f00
- [x] Task: Conductor - User Manual Verification 'Phase 2: Scottie Modes' (Protocol in workflow.md) 6734f00

## Phase 3: Robot Modes (Color & B&W) [checkpoint: 6734f00]
- [x] Task: Implement `decode_robot_color` to handle YCrCb components and subsampling. 6734f00
- [x] Task: Implement `decode_robot_bw` (output as RGB P6 PPM). 6734f00
- [x] Task: Integrate Robot modes into `sstv_decode`. 6734f00
- [x] Task: Add test cases for all Robot modes to the verification suite. 6734f00
- [x] Task: Conductor - User Manual Verification 'Phase 3: Robot Modes' (Protocol in workflow.md) 6734f00

## Phase 4: PD Modes (PD-50 to PD-240) [checkpoint: 6734f00]
- [x] Task: Implement `decode_pd` to handle 2-line-per-scanline composite encoding. 6734f00
- [x] Task: Integrate PD modes into `sstv_decode`. 6734f00
- [x] Task: Add test cases for all PD modes to the verification suite. 6734f00
- [x] Task: Conductor - User Manual Verification 'Phase 4: PD Modes' (Protocol in workflow.md) 6734f00

## Phase 5: Finalization and Status Update [checkpoint: 6734f00]
- [x] Task: Update `docs/supported.md` to reflect "Full" decoder support for all modes. 6734f00
- [x] Task: Run full regression test suite (`make generate-tests`). 6734f00
- [x] Task: Conductor - User Manual Verification 'Phase 5: Finalization' (Protocol in workflow.md) 6734f00

## Phase: Review Fixes
- [x] Task: Apply review suggestions faafd94
