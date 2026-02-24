const SSTV_MODES = [
    { id: "m1", name: "Martin M1", width: 320, height: 256 },
    { id: "m2", name: "Martin M2", width: 320, height: 256 },
    { id: "m3", name: "Martin M3", width: 320, height: 128 },
    { id: "m4", name: "Martin M4", width: 320, height: 128 },
    { id: "s1", name: "Scottie S1", width: 320, height: 256 },
    { id: "s2", name: "Scottie S2", width: 320, height: 256 },
    { id: "s3", name: "Scottie S3", width: 320, height: 128 },
    { id: "s4", name: "Scottie S4", width: 320, height: 128 },
    { id: "r12", name: "Robot 12", width: 160, height: 120 },
    { id: "r24", name: "Robot 24", width: 160, height: 120 },
    { id: "r36", name: "Robot 36", width: 320, height: 240 },
    { id: "r72", name: "Robot 72", width: 320, height: 240 },
    { id: "rb8", name: "Robot BW 8", width: 160, height: 120 },
    { id: "rb12", name: "Robot BW 12", width: 160, height: 120 },
    { id: "rb24", name: "Robot BW 24", width: 320, height: 240 },
    { id: "rb36", name: "Robot BW 36", width: 320, height: 240 },
    { id: "pd50", name: "PD 50", width: 320, height: 240 },
    { id: "pd90", name: "PD 90", width: 320, height: 240 },
    { id: "pd120", name: "PD 120", width: 640, height: 480 },
    { id: "pd160", name: "PD 160", width: 512, height: 384 },
    { id: "pd180", name: "PD 180", width: 640, height: 480 },
    { id: "pd240", name: "PD 240", width: 640, height: 480 }
];

let wasmEncode, wasmDecode, wasmFree;

Module.onRuntimeInitialized = () => {
    wasmEncode = Module.cwrap('wasm_encode', 'number', ['number', 'string', 'number', 'number']);
    wasmDecode = Module.cwrap('wasm_decode', 'number', ['number', 'number', 'number', 'number', 'number']);
    wasmFree = Module.cwrap('wasm_free', 'void', ['number']);
    console.log("WASM Runtime Initialized");
    document.dispatchEvent(new CustomEvent('sstv-ready'));
};

async function processEncode(imageFile, modeId, sampleRate = 11025) {
    const mode = SSTV_MODES.find(m => m.id === modeId);
    if (!mode) throw new Error("Invalid mode");

    // Load and resize image using Canvas
    const img = await loadImage(imageFile);
    const canvas = document.createElement('canvas');
    canvas.width = mode.width;
    canvas.height = mode.height;
    const ctx = canvas.getContext('2d');
    
    // Draw centered cover
    const scale = Math.max(mode.width / img.width, mode.height / img.height);
    const x = (mode.width / 2) - (img.width / 2) * scale;
    const y = (mode.height / 2) - (img.height / 2) * scale;
    ctx.drawImage(img, x, y, img.width * scale, img.height * scale);

    const imageData = ctx.getImageData(0, 0, mode.width, mode.height);
    const rgbData = new Uint8Array(mode.width * mode.height * 3);
    for (let i = 0; i < mode.width * mode.height; i++) {
        rgbData[i * 3 + 0] = imageData.data[i * 4 + 0];
        rgbData[i * 3 + 1] = imageData.data[i * 4 + 1];
        rgbData[i * 3 + 2] = imageData.data[i * 4 + 2];
    }

    // Allocate WASM memory
    const rgbPtr = Module._malloc(rgbData.length);
    Module.HEAPU8.set(rgbData, rgbPtr);
    const outSizePtr = Module._malloc(4);

    // Call WASM
    const wavPtr = wasmEncode(rgbPtr, modeId, sampleRate, outSizePtr);
    const outSize = Module.getValue(outSizePtr, 'i32');

    // Extract result
    const wavPcm = new Uint8Array(Module.HEAPU8.buffer, wavPtr, outSize);
    const wavBlob = createWavBlob(wavPcm, sampleRate);

    // Cleanup
    Module._free(rgbPtr);
    Module._free(outSizePtr);
    wasmFree(wavPtr);

    return { wavBlob, canvas };
}

async function processDecode(wavFile) {
    const pcmData = await extractPcmData(wavFile);
    
    // Allocate WASM memory
    const pcmPtr = Module._malloc(pcmData.length);
    Module.HEAPU8.set(pcmData, pcmPtr);
    const outWidthPtr = Module._malloc(4);
    const outHeightPtr = Module._malloc(4);
    const outVisPtr = Module._malloc(4);

    // Call WASM
    const rgbPtr = wasmDecode(pcmPtr, pcmData.length, outWidthPtr, outHeightPtr, outVisPtr);
    
    if (rgbPtr === 0) {
        Module._free(pcmPtr);
        Module._free(outWidthPtr);
        Module._free(outHeightPtr);
        Module._free(outVisPtr);
        throw new Error("Decoding failed or no VIS header found.");
    }

    const width = Module.getValue(outWidthPtr, 'i32');
    const height = Module.getValue(outHeightPtr, 'i32');
    const vis = Module.getValue(outVisPtr, 'i32');

    // Extract RGB data
    const rgbResult = new Uint8Array(Module.HEAPU8.buffer, rgbPtr, width * height * 3);
    
    // Render to Canvas
    const canvas = document.createElement('canvas');
    canvas.width = width;
    canvas.height = height;
    const ctx = canvas.getContext('2d');
    const imageData = ctx.createImageData(width, height);
    for (let i = 0; i < width * height; i++) {
        imageData.data[i * 4 + 0] = rgbResult[i * 3 + 0];
        imageData.data[i * 4 + 1] = rgbResult[i * 3 + 1];
        imageData.data[i * 4 + 2] = rgbResult[i * 3 + 2];
        imageData.data[i * 4 + 3] = 255;
    }
    ctx.putImageData(imageData, 0, 0);

    // Cleanup
    Module._free(pcmPtr);
    Module._free(outWidthPtr);
    Module._free(outHeightPtr);
    Module._free(outVisPtr);
    wasmFree(rgbPtr);

    return { canvas, vis, mode: SSTV_MODES.find(m => m.vis === vis) };
}

function loadImage(file) {
    return new Promise((resolve, reject) => {
        const img = new Image();
        img.onload = () => resolve(img);
        img.onerror = reject;
        img.src = URL.createObjectURL(file);
    });
}
