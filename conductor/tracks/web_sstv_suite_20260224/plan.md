# Implementation Plan - Web-based SSTV Suite

## Phase 1: WASM Bridge and Build System [checkpoint: ]
- [ ] Task: Create `src/wasm_bridge.c` to wrap existing encoder/decoder logic for WebAssembly.
- [ ] Task: Update `Makefile` with `emcc` targets to generate `sstv.js` and `sstv.wasm`.
- [ ] Task: Verify the WASM build by calling a simple exported function from a Node.js script or minimal HTML.
- [ ] Task: Conductor - User Manual Verification 'Phase 1: WASM Bridge' (Protocol in workflow.md)

## Phase 2: Core JavaScript Logic [checkpoint: ]
- [ ] Task: Implement `SSTVModule` wrapper in JS to handle WASM memory allocation and data transfer (TypedArrays to C pointers).
- [ ] Task: Implement client-side image processing (Canvas resizing/cropping to exact mode dimensions).
- [ ] Task: Implement WAV file generation and download logic in JS.
- [ ] Task: Conductor - User Manual Verification 'Phase 2: JS Core' (Protocol in workflow.md)

## Phase 3: Web UI Implementation [checkpoint: ]
- [ ] Task: Create `web/index.html` with a modern, responsive layout.
- [ ] Task: Implement "Encode" view: Image upload, mode selection dropdown, progress indicator, and download link.
- [ ] Task: Implement "Decode" view: WAV upload, visual feedback during processing, and result image display.
- [ ] Task: Apply modern CSS styling.
- [ ] Task: Conductor - User Manual Verification 'Phase 3: Web UI' (Protocol in workflow.md)

## Phase 4: Final Polish and Documentation [checkpoint: ]
- [ ] Task: Update `README.md` with instructions for building and running the web application.
- [ ] Task: Ensure all supported modes are correctly mapped in the UI.
- [ ] Task: Final cross-browser verification (Chrome, Firefox, Safari).
- [ ] Task: Conductor - User Manual Verification 'Phase 4: Final Polish' (Protocol in workflow.md)
