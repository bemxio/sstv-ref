# Specification: Complete Decoder Suite

## Overview
Expand the `sstv_decode` tool to support all remaining SSTV modes defined in the project scope, excluding Scottie DX. This includes the remaining Martin modes, Scottie modes (S1-S4), Robot (Color and B&W), and PD modes. The goal is to provide a robust, comprehensive decoder that automatically identifies and decodes any supported SSTV signal from a WAV file.

## Functional Requirements
- **Automated Detection:** Correctly identify all supported modes via their VIS codes.
- **Support for Remaining Systems:**
    - **Martin:** M2, M3, M4.
    - **Scottie:** S1, S2, S3, S4.
    - **Robot Color:** 12, 24, 36, 72.
    - **Robot B&W:** 8, 12, 24, 36.
    - **PD Modes:** 50, 90, 120, 160, 180, 240.
- **Output Format:** All modes, including Robot B&W, shall be output as **P6 (RGB) PPM** files for consistency.
- **Timing Robustness:** Utilize the high-precision cumulative timing logic established during the Martin M1 implementation to ensure stable decodes across all lines.

## Technical Requirements
- **System-Specific Decoders:** Implement distinct decoding functions for each major system (e.g., `decode_scottie`, `decode_robot_color`, `decode_robot_bw`, `decode_pd`).
- **Shared DSP Utilities:** Reuse the Goertzel-based frequency estimation and component decoding logic.
- **Memory Efficiency:** Handle large resolutions (e.g., PD-240 at 640x480) without excessive memory overhead.

## Acceptance Criteria
For each newly implemented mode:
- [ ] Correctly identifies the mode ID from the WAV file.
- [ ] Generates a PPM file with correct dimensions and color alignment.
- [ ] Output file size and visual quality are consistent with reference decodes.
- [ ] **Round-trip Verification:** The decoded PPM can be re-encoded by `sstv_encode` and the resulting WAV is verified as valid.

## Out of Scope
- Support for modes not listed in `docs/supported.md`.
- Live audio stream decoding (file-based only).
- Scottie DX mode.
