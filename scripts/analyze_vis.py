import numpy as np
from scipy.io import wavfile
import sys

def analyze_vis(filename):
    sample_rate, data = wavfile.read(filename)
    if data.dtype == np.int16:
        data = data.astype(np.float32) / 32767.0
    
    # Precise timing matching C code (fixed)
    # Mode 44: 0101100. LSB first: 0, 0, 1, 1, 0, 1, 0. 
    # Parity (even): count(1s)=3, so parity=1.
    segments = [
        ("Leader 1", 300, 1900),
        ("Break", 10, 1200),
        ("Leader 2", 300, 1900),
        ("Start Bit", 30, 1200),
        ("Bit 0", 30, 1300), # 0
        ("Bit 1", 30, 1300), # 0
        ("Bit 2", 30, 1100), # 1
        ("Bit 3", 30, 1100), # 1
        ("Bit 4", 30, 1300), # 0
        ("Bit 5", 30, 1100), # 1
        ("Bit 6", 30, 1300), # 0
        ("Parity", 30, 1100), # 1 (Even)
        ("Stop Bit", 30, 1200)
    ]
    
    print(f"Final Verification of {filename}")
    print(f"{'Segment':<15} | {'Start (ms)':<10} | {'Freq (Hz)':<10} | {'Expected':<10} | {'Status'}")
    print("-" * 70)
    
    current_sample = 0
    for name, duration, expected_freq in segments:
        num_samples = int(duration * sample_rate / 1000.0)
        segment_data = data[current_sample:current_sample + num_samples]
        
        if len(segment_data) > 0:
            fft_data = np.abs(np.fft.rfft(segment_data))
            freqs = np.fft.rfftfreq(len(segment_data), 1.0/sample_rate)
            idx = np.argmax(fft_data)
            freq = freqs[idx]
        else:
            freq = 0
            
        status = "OK" if abs(freq - expected_freq) < 50 else "FAIL"
        print(f"{name:<15} | {current_sample * 1000.0 / sample_rate:<10.1f} | {freq:<10.1f} | {expected_freq:<10.1f} | {status}")
        current_sample += num_samples

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python analyze_vis.py <wav_file>")
    else:
        analyze_vis(sys.argv[1])
