# Specification: Implement Scottie SSTV Modes (S1, S2, S3, S4)

## Overview
This track involves implementing the Scottie family of SSTV modes (S1, S2, S3, and S4) in the `sstv_encode` tool. These modes use a unique scan-line sequence and timings compared to the Martin modes already implemented.

## Functional Requirements
- **Scottie Mode Support:** Implement S1, S2, S3, and S4 modes.
- **Resolution:** All Scottie modes will use a horizontal resolution of **320 pixels**.
    - S1 & S2: 256 lines.
    - S3 & S4: 128 lines.
- **Scan-line Sequence:**
    1. 1.5ms Gap (1500 Hz)
    2. Green component scan
    3. 1.5ms Gap (1500 Hz)
    4. Blue component scan
    5. 9.0ms Sync pulse (1200 Hz)
    6. 1.5ms Gap (1500 Hz)
    7. Red component scan
- **Timings (Color Scans):**
    - S1 & S3: 138.240 ms per component.
    - S2 & S4: 88.064 ms per component.
- **VIS Codes:**
    - S1: 60
    - S2: 56
    - S3: 52
    - S4: 48
- **CLI Update:** Update `sstv_encode` to support `--mode s1|s2|s3|s4`.
- **Makefile Update:** Add Scottie modes to the `generate-tests` target for end-to-end verification.

## Documentation Updates
- Update `docs/supported.md` with correct resolutions and "Implemented" status for Scottie S1-S4.
- Update `docs/sstv_modes.json` to reflect 320-pixel width for all Scottie modes.
- Add Scottie usage examples to `README.md`.

## Technical Requirements
- Define Scottie constants in a new `src/scottie_modes.h` or consolidate with `src/martin_modes.h` into a more generic header.
- Implement the Scottie-specific scan-line logic in `src/main.c`.
- Use cumulative double-precision timing to prevent sample drift.

## Acceptance Criteria
- [ ] `sstv_encode` successfully generates WAV files for Scottie S1, S2, S3, and S4.
- [ ] `make generate-tests` passes for all Scottie modes (WAVs generated and decoded by `sstv` tool).
- [ ] All Scottie modes use 320-pixel width.
- [ ] Documentation is accurately updated.
