# Specification: SSTV Decoder (sstv_decode)

## Overview
Implement a command-line tool `sstv_decode` that searches for and decodes SSTV signals from WAV files. The initial version will focus on robust VIS header detection and decoding of the Martin M1 format.

## Functional Requirements
- **Input:** Takes a mono or stereo WAV file as input (converting to mono internally if needed).
- **VIS Header Search:**
    - Scans the entire WAV file for the standard VIS leader (1900 Hz), break (1200 Hz), and digital code bits.
    - Does not assume the signal starts at the first sample.
- **Frequency Detection:** Uses a robust FFT or Filter Bank approach to accurately identify SSTV frequencies (1100 Hz to 2300 Hz).
- **Mode Support:** 
    - Initial support for **Martin M1** (VIS code 44).
    - The architecture should allow adding other modes (Scottie, Robot, PD) in future tracks.
- **Image Output:**
    - Decodes the video scan-lines into pixel data.
    - Writes the resulting image to a **PPM** file.
    - **Auto-naming:** The output filename should be derived from the detected mode (e.g., `martin_m1.ppm`).
- **Error Handling:**
    - If no valid VIS header is found, the tool must output "No SSTV signal detected" and return a non-zero exit code.
    - Handles corrupted scan-lines gracefully where possible.

## Technical Requirements
- **Language:** Vanilla C (standard C11).
- **Signal Processing:** 
    - Implement a sliding window frequency analysis.
    - Support various sample rates (defaulting to the project's standard 11025 Hz but flexible).
- **Build System:** Integrated into the existing `Makefile`.

## Acceptance Criteria
- [ ] `sstv_decode` can find a VIS header in a WAV file with leading silence.
- [ ] `sstv_decode` correctly identifies Martin M1 mode and decodes the image.
- [ ] Output image dimensions and colors match the original encoded test image.
- [ ] Tool returns non-zero when given a WAV file without an SSTV signal.
