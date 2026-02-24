# Specification: Implement Robot Color SSTV Modes

## Overview
This track involves implementing the Robot Color family of SSTV modes (12, 24, 36, and 72) in the `sstv_encode` tool. These modes differ significantly from the previously implemented RGB modes (Martin/Scottie) as they utilize the YCrCb color space and involve chroma subsampling (4:2:0 or 4:2:2).

## Functional Requirements
- **Robot Color Support:** Implement Robot 12, 24, 36, and 72 modes.
- **Color Space Conversion:**
    - Automatically convert input RGB (from PPM) to YCrCb.
    - Implement appropriate subsampling:
        - **4:2:0 (Robot 12, 36):** Chroma components (Cr, Cb) are averaged over 2 scan-lines.
        - **4:2:2 (Robot 24, 72):** Chroma components are sent for every scan-line but at half the horizontal resolution.
- **Scan-line Sequence (Typical):**
    1. Sync pulse (1200 Hz)
    2. Sync porch (1500 Hz)
    3. Y (Luminance) component
    4. Chroma separator (1500 Hz)
    5. Cr (Chroma R-Y) component
    6. Chroma separator (1500 Hz)
    7. Cb (Chroma B-Y) component
- **Resolution and Timings:**
    - **Robot 12:** 160x120, 12s, 4:2:0, VIS 0.
    - **Robot 24:** 160x120, 24s, 4:2:2, VIS 4.
    - **Robot 36:** 320x240, 36s, 4:2:0, VIS 8.
    - **Robot 72:** 320x240, 72s, 4:2:2, VIS 12.
- **CLI Update:** Update `sstv_encode` to support `--mode r12|r24|r36|r72`.
- **Makefile Update:** Add Robot modes to the `generate-tests` target.

## Technical Requirements
- Implement a robust `rgb_to_ycrcb` conversion utility.
- Handle chroma averaging for 4:2:0 modes.
- Maintain cumulative double-precision timing to prevent drift.

## Acceptance Criteria
- [ ] `sstv_encode` generates valid WAV files for Robot 12, 24, 36, and 72.
- [ ] `make generate-tests` passes for all 4 Robot modes.
- [ ] Decoded images from generated WAVs show correct colors and geometry.
