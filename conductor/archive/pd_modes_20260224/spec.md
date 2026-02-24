# Specification: Implement PD SSTV Modes

## Overview
This track involves implementing the PD family of SSTV modes (PD-50, PD-90, PD-120, PD-160, PD-180, and PD-240) in the `sstv_encode` tool. These modes are characterized by high-resolution YCrCb 4:2:0 encoding where two image lines are compressed into a single transmitted scanline.

## Functional Requirements
- **PD Mode Support:** Implement all standard PD modes:
    - PD-50: 320x240, VIS 93
    - PD-90: 320x240, VIS 99
    - PD-120: 640x480, VIS 95
    - PD-160: 512x384, VIS 98
    - PD-180: 640x480, VIS 96
    - PD-240: 640x480, VIS 97
- **Color Space & Subsampling:**
    - Use YCrCb color space.
    - Implement 4:2:0 subsampling where Cr and Cb are averaged from two source lines.
- **Scanline Structure:**
    - Each transmitted scanline encodes two image lines.
    - Sequence: 20ms Sync (1200 Hz) -> 2.08ms Black Gap (1500 Hz) -> Y1 -> Cr -> Cb -> Y2.
    - Timings per component (Y1, Cr, Cb, Y2) are equal and mode-dependent.
- **CLI Update:** Update `sstv_encode` to support `--mode pd50|pd90|pd120|pd160|pd180|pd240`.
- **Makefile Update:** Integrate PD modes into the `generate-tests` target.

## Technical Requirements
- **Composite Encoding:** The encoder loop will process source image lines in pairs (y, y+1) to produce a single transmitted scanline.
- **Precision:** Use double-precision cumulative timing to prevent sample drift over long transmission times (up to 4 minutes).
- **Memory:** Ensure efficient handling of larger resolutions (up to 640x480).

## Acceptance Criteria
- [ ] `sstv_encode` generates valid WAV files for all 6 PD modes.
- [ ] `make generate-tests` passes for all PD modes using the `sstv` decoder tool.
- [ ] Decoded images maintain correct aspect ratio and color fidelity.

## Out of Scope
- Automatic image resizing (input images must match mode resolution).
- Support for obscure PD variants (e.g., PD-290).
