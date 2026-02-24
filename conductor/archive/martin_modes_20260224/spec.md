# Specification: Implement Martin M2, M3, and M4 Modes

## Overview
This track involves extending the current SSTV encoder to support the remaining Martin modes: Martin M2, Martin M3, and Martin M4. This includes defining their specific timing constants, updating the CLI to allow mode selection, and ensuring proper encoding for various resolutions.

## Functional Requirements
- **Unified Constants:** Consolidate Martin mode timings into a single `src/martin_modes.h`.
- **Mode Implementation:**
    - **Martin M2:** 160 x 256, G-B-R, VIS 40, Sync 4.862ms, Color 73.216ms, Gap 0.572ms.
    - **Martin M3:** 320 x 128, G-B-R, VIS 36, Sync 4.862ms, Color 146.432ms, Gap 0.572ms.
    - **Martin M4:** 160 x 128, G-B-R, VIS 32, Sync 4.862ms, Color 73.216ms, Gap 0.572ms.
- **CLI Selection:** Update `sstv_encode` to accept a mode flag (e.g., `./sstv_encode --mode m2 input.ppm output.wav`).
- **Validation:** Ensure correct input image resolution for the selected mode.

## Technical Requirements
- Use cumulative double-precision timing (as implemented for M1) for all modes to prevent drift.
- Correctly map VIS codes (40, 36, 32) in the header generation.

## Acceptance Criteria
- [ ] `sstv_encode` supports `--mode` flag for m1, m2, m3, m4.
- [ ] Each mode generates a WAV file with correct total duration and sample count.
- [ ] Generated audio for M2, M3, and M4 is correctly decoded by `/usr/local/bin/sstv`.
- [ ] Unit tests verify timing constants for all four Martin modes.

## Out of Scope
- Support for Scottie, Robot, or PD modes (these will be separate tracks).
- Automatic image resizing (input images must match the target resolution).
