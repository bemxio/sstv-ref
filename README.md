# sstv-ref

sstv-ref is a collection of code and data files that can be used to implement and test 
slow scan television formats which are in use in amateur radio. They are the creation 
of Mark VandeWettering (K6HX) with help from various AI coding agents, primarily 
Gemini CLI.

## Description

This project provides high-quality CLI tools and a web-based interface for encoding images 
into SSTV audio signals and decoding SSTV WAV files back into images. The implementation 
focuses on precise timing and adherence to specifications.

## Usage (CLI)

Compile the encoder and decoder:
```bash
make
```

Encode an image:
```bash
./sstv_encode --mode m1 input.ppm output.wav
```

Decode a WAV file:
```bash
./sstv_decode input.wav output.ppm
```

### Command-line Options (Encoder)

- `--mode <name>`: Specify the SSTV mode (e.g., `m1`, `s1`, `r36`, `pd120`).
- `-s <samplerate>`: Specify the output sample rate in Hz.
  - Supported rates: 8000, 11025, 16000, 22050, 32000, 44100, 48000.
  - Default rate: 11025 Hz.

## Usage (Web)

The project includes a single-page web application that runs the encoding and decoding 
logic entirely in your browser using WebAssembly.

To build the web suite (requires [Emscripten](https://emscripten.org/)):
```bash
make wasm
```

To run the web suite locally:
1. Navigate to the `web/` directory.
2. Serve the directory using a local web server (e.g., `python3 -m http.server`).
3. Open `http://localhost:8000` in your browser.

## Modes supported

- **Martin:** M1, M2, M3, M4 (Implemented)
- **Scottie:** S1, S2, S3, S4 (Implemented)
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
