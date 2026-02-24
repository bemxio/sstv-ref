# Specification: Implement Robot B&W SSTV Modes

## Overview
This track involves implementing the Robot Black & White (B&W) family of SSTV modes (8, 12, 24, and 36) in the `sstv_encode` tool. These modes are grayscale and represent the legacy of SSTV transmission. They will use the "rb" prefix for CLI mode selection.

## Functional Requirements
- **Robot B&W Support:** Implement rb8, rb12, rb24, and rb36 modes.
- **Grayscale Derivation:**
    - Use the Luminance (Y) component from the existing RGB-to-YCrCb conversion logic to represent grayscale values.
- **Scan-line Sequence:**
    1. Sync pulse (1200 Hz)
    2. Sync porch (1500 Hz) - Defaulting to 3.0ms for consistency with Robot Color modes where appropriate.
    3. Video scan (Y component)
- **Resolution and Timings (Estimated from docs):**
    - **rb8:** 160x120, Sync 7.0ms, Porch 3.0ms, Scan 56.0ms (Total 66.0ms, ~909 lpm). VIS 2.
    - **rb12:** 160x120, Sync 7.0ms, Porch 3.0ms, Scan 90.0ms (Total 100.0ms, 600 lpm). VIS 6.
    - **rb24:** 320x240, Sync 9.0ms, Porch 3.0ms, Scan 88.0ms (Total 100.0ms, 600 lpm). VIS 10.
    - **rb36:** 320x240, Sync 9.0ms, Porch 3.0ms, Scan 138.0ms (Total 150.0ms, 400 lpm). VIS 14.
- **CLI Update:** Update `sstv_encode` to support `--mode rb8|rb12|rb24|rb36`.
- **Makefile Update:** Add Robot B&W modes to the `generate-tests` target.

## Technical Requirements
- Utilize existing `rgb_to_ycrcb` for pixel value calculation.
- Maintain cumulative double-precision timing to prevent sample drift.
- Ensure proper VIS header generation for codes 2, 6, 10, and 14.

## Acceptance Criteria
- [ ] `sstv_encode` generates valid WAV files for all 4 Robot B&W modes.
- [ ] `make generate-tests` executes without errors for these modes.
- [ ] Generated audio reflects the correct timing and grayscale intensity when analyzed.
