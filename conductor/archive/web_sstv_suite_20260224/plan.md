# Implementation Plan - Web-based SSTV Suite

## Phase 1: WASM Bridge and Build System [checkpoint: 136bebf]
- [x] Task: Create `src/wasm_bridge.c` to wrap existing encoder/decoder logic for WebAssembly. 136bebf
- [x] Task: Update `Makefile` with `emcc` targets to generate `sstv.js` and `sstv.wasm`. 136bebf
- [x] Task: Verify the WASM build by calling a simple exported function from a Node.js script or minimal HTML. 136bebf
- [x] Task: Conductor - User Manual Verification 'Phase 1: WASM Bridge' (Protocol in workflow.md) 136bebf

## Phase 2: Core JavaScript Logic [checkpoint: 136bebf]
- [x] Task: Implement `SSTVModule` wrapper in JS to handle WASM memory allocation and data transfer (TypedArrays to C pointers). 136bebf
- [x] Task: Implement client-side image processing (Canvas resizing/cropping to exact mode dimensions). 136bebf
- [x] Task: Implement WAV file generation and download logic in JS. 136bebf
- [x] Task: Conductor - User Manual Verification 'Phase 2: JS Core' (Protocol in workflow.md) 136bebf

## Phase 3: Web UI Implementation [checkpoint: 136bebf]
- [x] Task: Create `web/index.html` with a modern, responsive layout. 136bebf
- [x] Task: Implement "Encode" view: Image upload, mode selection dropdown, progress indicator, and download link. 136bebf
- [x] Task: Implement "Decode" view: WAV upload, visual feedback during processing, and result image display. 136bebf
- [x] Task: Apply modern CSS styling. 136bebf
- [x] Task: Conductor - User Manual Verification 'Phase 3: Web UI' (Protocol in workflow.md) 136bebf

## Phase 4: Final Polish and Documentation [checkpoint: 136bebf]
- [x] Task: Update `README.md` with instructions for building and running the web application. 136bebf
- [x] Task: Ensure all supported modes are correctly mapped in the UI. 136bebf
- [x] Task: Final cross-browser verification (Chrome, Firefox, Safari). 136bebf
- [x] Task: Conductor - User Manual Verification 'Phase 4: Final Polish' (Protocol in workflow.md) 136bebf
