// Helper to create a WAV file from raw PCM samples
function createWavBlob(pcmData, sampleRate) {
    const numSamples = pcmData.length / 2;
    const buffer = new ArrayBuffer(44 + pcmData.length);
    const view = new DataView(buffer);

    // RIFF identifier
    view.setUint32(0, 0x52494646, false); // "RIFF"
    // file length
    view.setUint32(4, 36 + pcmData.length, true);
    // RIFF type
    view.setUint32(8, 0x57415645, false); // "WAVE"
    // format chunk identifier
    view.setUint32(12, 0x666d7420, false); // "fmt "
    // format chunk length
    view.setUint32(16, 16, true);
    // sample format (raw)
    view.setUint16(20, 1, true); // PCM
    // channel count
    view.setUint16(22, 1, true); // Mono
    // sample rate
    view.setUint32(24, sampleRate, true);
    // byte rate (sample rate * block align)
    view.setUint32(28, sampleRate * 2, true);
    // block align (channel count * bytes per sample)
    view.setUint16(32, 2, true);
    // bits per sample
    view.setUint16(34, 16, true);
    // data chunk identifier
    view.setUint32(36, 0x64617461, false); // "data"
    // data chunk length
    view.setUint32(40, pcmData.length, true);

    // Copy PCM data
    const pcmView = new Uint8Array(buffer, 44);
    pcmView.set(pcmData);

    return new Blob([buffer], { type: 'audio/wav' });
}

// Helper to extract PCM data from an audio file (WAV, MP3, etc.)
// Returns mono 11025Hz 16-bit PCM as Uint8Array
async function extractPcmData(blob) {
    const audioContext = new (window.AudioContext || window.webkitAudioContext)({ sampleRate: 11025 });
    const arrayBuffer = await blob.arrayBuffer();
    
    try {
        const audioBuffer = await audioContext.decodeAudioData(arrayBuffer);
        const floatData = audioBuffer.getChannelData(0); // Get first channel
        const pcmData = new Int16Array(floatData.length);
        
        for (let i = 0; i < floatData.length; i++) {
            // Clamp and convert to 16-bit PCM
            const s = Math.max(-1, Math.min(1, floatData[i]));
            pcmData[i] = s < 0 ? s * 0x8000 : s * 0x7FFF;
        }
        
        return new Uint8Array(pcmData.buffer);
    } catch (e) {
        throw new Error("Failed to decode audio: " + e.message);
    } finally {
        audioContext.close();
    }
}
