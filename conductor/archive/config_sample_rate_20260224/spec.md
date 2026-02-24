# Specification: Configurable Output Sample Rate

## Overview
This feature allows users to specify the sample rate of the generated SSTV audio (WAV file). Currently, the encoder is hardcoded to 44100 Hz. Changing the default to 11025 Hz and providing a command-line option will significantly reduce file size and provide more flexibility for different hardware and software environments.

## Functional Requirements
- **Configurable Rate:** The user must be able to specify an output sample rate via a new command-line argument `-s`.
- **New Default:** The default sample rate shall be changed from 44100 Hz to 11025 Hz if the `-s` flag is not provided.
- **Validation:** The encoder shall only accept standard sample rates: 8000, 11025, 16000, 22050, 32000, 44100, and 48000 Hz. If an invalid rate is provided, the tool should display an error and exit.
- **Preserved Signal Integrity:** The encoding algorithms must continue to produce accurate SSTV signals at the requested sample rate, maintaining all timing specifications (sync pulses, gaps, pixel durations).

## Technical Requirements
- **CLI Parsing:** Update `src/main.c` to handle the `-s` argument (consistent with existing `--mode` handling).
- **Global Sample Rate:** Replace the hardcoded `SAMPLE_RATE` macro/define with a variable that can be set at runtime.
- **Buffer Allocation:** Ensure that audio buffer allocations are calculated based on the dynamic sample rate.
- **Waveform Generation:** The `generate_sine` function and other waveform utilities must correctly utilize the provided sample rate for frequency-to-phase-increment calculations.

## Acceptance Criteria
- [ ] `./sstv_encode --mode m1 input.ppm output.wav` produces a 11025 Hz WAV file by default.
- [ ] `./sstv_encode -s 44100 --mode m1 input.ppm output.wav` produces a 44100 Hz WAV file.
- [ ] `./sstv_encode -s 9999 --mode m1 input.ppm output.wav` fails with a descriptive error message.
- [ ] Generated audio at 11025 Hz can be correctly decoded by standard SSTV software (e.g., the `sstv` tool).
- [ ] All existing and new automated tests pass.

## Out of Scope
- Support for non-standard or extremely high sample rates (> 48000 Hz).
- Re-sampling existing audio files.
