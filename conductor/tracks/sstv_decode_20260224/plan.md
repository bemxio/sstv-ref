# Implementation Plan - SSTV Decoder (Martin M1)

## Phase 1: Scaffolding and Infrastructure [checkpoint: 28ba19d]
- [x] Task: Update `Makefile` to include `sstv_decode` target and any new dependencies. 28ba19d
- [x] Task: Create `src/decode_main.c` with basic CLI argument parsing. 28ba19d
- [x] Task: Implement a basic WAV reader for the decoder (sharing `src/wav.c` logic if possible). 28ba19d
- [x] Task: Conductor - User Manual Verification 'Phase 1: Scaffolding and Infrastructure' (Protocol in workflow.md) 28ba19d

## Phase 2: Signal Processing & Frequency Detection [checkpoint: 039522d]
- [x] Task: Implement a sliding-window frequency estimator (e.g., using Goertzel filters for speed and precision). 039522d
- [x] Task: Write unit tests to verify frequency detection accuracy across the SSTV range (1100-2300 Hz). 039522d
- [x] Task: Conductor - User Manual Verification 'Phase 2: Signal Processing' (Protocol in workflow.md) 039522d

## Phase 3: VIS Detection and Mode Identification [checkpoint: adf4328]
- [x] Task: Implement logic to scan the audio stream for the 1900 Hz leader and 1200 Hz break. adf4328
- [x] Task: Implement VIS bit decoding (LSB first, even parity) to identify the mode ID. adf4328
- [x] Task: Write unit tests using synthetic WAV files containing valid VIS headers. adf4328
- [x] Task: Conductor - User Manual Verification 'Phase 3: VIS Detection' (Protocol in workflow.md) adf4328

## Phase 4: Martin M1 Decoder Implementation [checkpoint: a79f485]
- [x] Task: Implement the Martin M1 scan-line sequence logic (Sync -> Gap -> Green -> Gap -> Blue -> Gap -> Red -> Gap). a79f485
- [x] Task: Implement pixel frequency-to-intensity mapping. a79f485
- [x] Task: Integrate with PPM writer to save the decoded frame. a79f485
- [x] Task: End-to-end test: Encode a test image, add silence, and decode it back to PPM. a79f485
- [x] Task: Conductor - User Manual Verification 'Phase 4: Martin M1 Decoder' (Protocol in workflow.md) a79f485

## Phase: Review Fixes
- [x] Task: Fix frequency resolution and black image issues in DSP 068fcdd
- [x] Task: Fix horizontal jitter and alignment via per-line re-sync 068fcdd
- [x] Task: Implement high-precision cumulative timing for stable decodes 068fcdd
