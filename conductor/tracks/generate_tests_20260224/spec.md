# Specification: End-to-End Encoder Verification Makefile Target

## Overview
Add a new `Makefile` target, `generate-tests`, that automates the end-to-end verification of the SSTV encoder. For every supported and implemented mode, the target will generate a WAV file and then attempt to decode it using the external `sstv` tool.

## Functional Requirements
- **Automated Execution:** The `generate-tests` target should loop through all implemented SSTV modes (currently Martin M1, M2, M3, M4).
- **WAV Generation:** Use `./sstv_encode` to generate a WAV file from a corresponding test image in `inputs/`.
- **Decoding & Verification:** Use `/usr/local/bin/sstv` to decode the generated WAV.
- **Success Criteria:** A test is considered "passed" if the `sstv` tool exits with a status of 0.
- **Artifact Storage:** Store all generated WAVs and decoded PNGs in `tests/output/`.

## Technical Requirements
- **Directory Management:** Ensure `tests/output/` exists before running tests.
- **Cleanliness:** Add a `clean-tests` target to remove the contents of `tests/output/`.
- **Mode List:** The list of modes and their corresponding image dimensions should be easily maintainable within the `Makefile` or a helper script.

## Acceptance Criteria
- [ ] `make generate-tests` successfully processes Martin M1, M2, M3, and M4.
- [ ] Decoded PNGs are present in `tests/output/` after execution.
- [ ] The `Makefile` fails if any encoding or decoding step fails.
- [ ] `make clean-tests` removes all artifacts from `tests/output/`.
