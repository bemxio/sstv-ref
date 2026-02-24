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

Supported modes for `--mode`: `m1`, `m2`, `m3`, `m4` (Martin modes).

## Modes supported

- **Martin:** M1, M2, M3, M4 (Implemented)
- **Scottie:** S1, S2, and S3 (Planned)
- **Robot:** 24, 36, and 72 (Planned)
- **PD Modes:** Various (Planned)

Full list of modes and their status can be found in [docs/supported.md](docs/supported.md).
