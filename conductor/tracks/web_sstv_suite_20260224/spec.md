# Specification: Web-based SSTV Encoder/Decoder

## Overview
Create a modern, single-page web application that provides a user-friendly interface for encoding images into SSTV WAV files and decoding SSTV WAV files back into images. The application will leverage the project's existing Vanilla C codebase by compiling it to WebAssembly (WASM) using Emscripten.

## Functional Requirements
- **File Upload (Encode):** Users can upload an image (PNG, JPG, etc.).
- **Mode Selection:** Users can select any supported SSTV format (Martin, Scottie, Robot, PD).
- **Client-side Resizing:** The web application (via JavaScript/Canvas) will automatically resize and crop uploaded images to match the exact resolution of the selected SSTV mode.
- **WAV Download:** Generate a downloadable WAV file of the encoded signal.
- **File Upload (Decode):** Users can upload a WAV file containing an SSTV signal.
- **Image Download:** Display the decoded image and provide a download link (PPM or PNG).
- **Automated Detection:** The decoder should automatically identify the SSTV format from the uploaded WAV file.

## Technical Requirements
- **WebAssembly (WASM):** Use Emscripten to compile `src/*.c` into WASM.
- **JavaScript Bridge:** Export high-level C functions (e.g., `wasm_encode`, `wasm_decode`) to be called directly from JavaScript.
- **Vanilla JavaScript:** No heavy frontend frameworks; use standard Web APIs.
- **Modern Styling:** Use a clean, modern CSS approach (e.g., a lightweight framework or custom Flexbox/Grid) for a responsive layout.
- **Static Deployment:** The final output should be a set of static assets (HTML, CSS, JS, WASM) ready for hosting on GitHub Pages.

## Technical Scope (Bridge Functions)
- `uint8_t* wasm_encode(uint8_t* rgba_data, const char* mode, int* out_size)`: Takes raw pixel data, returns a pointer to the generated WAV buffer.
- `uint8_t* wasm_decode(uint8_t* wav_data, int wav_size, int* out_width, int* out_height)`: Takes raw WAV data, returns a pointer to the decoded RGB buffer.

## Acceptance Criteria
- [ ] A user can upload a high-res photo, select "Martin M1", and download a valid 11025Hz WAV file.
- [ ] A user can upload `bailey.wav` and see the decoded image rendered on the page.
- [ ] The UI is responsive and works correctly on modern desktop and mobile browsers.
- [ ] No server-side processing is required; all computation happens in the browser.
- [ ] The `Makefile` includes a target for generating the WASM build.
