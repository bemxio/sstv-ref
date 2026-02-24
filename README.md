# sstv-ref

sstv-ref is a collection of code and data files that can be used to implement and test 
slow scan television formats which are in use in amateur radio. They are the creation 
of Mark VandeWettering (K6HX) with help from various AI coding agents, primarily 
Gemini CLI.

## Description

This project provides high-quality CLI tools for encoding images into SSTV audio signals.
The implementation focuses on precise timing and adherence to specifications.

## Usage

Compile the encoder:
```bash
make
```

Encode an image:
```bash
./sstv_encode --mode m1 input.ppm output.wav
```

Supported modes for `--mode`: 
- **Martin:** `m1`, `m2`, `m3`, `m4`
- **Scottie:** `s1`, `s2`, `s3`, `s4`
- **Robot:** `r12`, `r24`, `r36`, `r72`, `rb8`, `rb12`, `rb24`, `rb36`
- **PD:** `pd50`, `pd90`, `pd120`, `pd160`, `pd180`, `pd240`

## Modes supported

- **Martin:** M1, M2, M3, M4 (Implemented)
- **Scottie:** S1, S2, S3, S4 (Implemented), DX (Planned)
- **Robot:** 12, 24, 36, 72 (Implemented)
- **Robot B&W:** 8, 12, 24, 36 (Implemented)
- **PD Modes:** 50, 90, 120, 160, 180, 240 (Implemented)

Full list of modes and their status can be found in [docs/supported.md](docs/supported.md).

## Verification

To run end-to-end verification of the encoder:
```bash
make generate-tests
```
This will generate WAV files and attempt to decode them using the `sstv` tool, saving results in `tests/output/`.
