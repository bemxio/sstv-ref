# Specification: Robot Color Decoder Bugfixes (R36 & R72)

## Overview
This track addresses significant rendering issues in the Robot color decoders within `sstv_decode`. Specifically, Robot 72 exhibits cumulative horizontal skew (slanted output), and Robot 36 shows "shadowing" likely caused by misalignment between luminance (Y) and chrominance (Cr/Cb) components.

## Problem Description
- **Robot 72 Skew:** The output image is slanted, indicating a cumulative timing drift or a sample-rate calculation error that compounds over the course of each scanline or across the frame.
- **Robot 36 Shadowing:** Luminance and chrominance components appear to be out of sync, causing ghosting or shadowing artifacts.
- **Root Cause Suspicions:** 
    - Cumulative rounding errors in sample-to-ms conversions.
    - Incorrect offsets for sub-components (Sync -> Porch -> Y -> Sep -> C).
    - Potential mismatch in component durations between encoder and decoder implementation.

## Functional Requirements
- **Precision Timing:** Refactor Robot decoder timing logic to use exact sample-aligned increments to eliminate cumulative drift.
- **Component Alignment:** Verify and correct the start/stop sample offsets for Y, Cr, and Cb components to ensure perfect registration.
- **Reference Parity:** The output of `sstv_decode` for Robot 36 and Robot 72 must achieve visual parity with the reference `sstv` tool output.

## Technical Requirements
- **Reproduction:** Use existing WAV files in `tests/output/` (e.g., `r36.wav`, `r72.wav`) to confirm the failure state.
- **DSP Refinement:** Audit `decode_robot_color` in `src/sstv_decode.c` against the encoder implementation in `src/main.c` and the spec `docs/sstv_04.pdf`.
- **BT.601 Verification:** Ensure the YCrCb to RGB conversion is correctly applied after aligning components.

## Acceptance Criteria
- [ ] Robot 72 output shows vertical color bars without any horizontal slant.
- [ ] Robot 36 output is sharp without ghosting or luminance/chroma shadows.
- [ ] Visual comparison against `sstv` tool output confirms alignment.
- [ ] Regression: Martin and Scottie decoders continue to function correctly.
