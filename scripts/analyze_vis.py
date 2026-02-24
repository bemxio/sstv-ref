import numpy as np
from scipy.io import wavfile
import sys

def analyze_vis(filename):
    sample_rate, data = wavfile.read(filename)
    if data.dtype == np.int16:
        data = data.astype(np.float32) / 32767.0
    
    # VIS segments (ms)
    segments = [
        ("Leader 1", 300),
        ("Break", 10),
        ("Leader 2", 300),
        ("Start Bit", 30),
        ("Bit 0", 30),
        ("Bit 1", 30),
        ("Bit 2", 30),
        ("Bit 3", 30),
        ("Bit 4", 30),
        ("Bit 5", 30),
        ("Bit 6", 30),
        ("Parity", 30),
        ("Stop Bit", 30)
    ]
    
    current_sample = 0
    print(f"{'Segment':<15} | {'Start (ms)':<10} | {'Freq (Hz)':<10}")
    print("-" * 40)
    
    for name, duration in segments:
        num_samples = int(duration * sample_rate / 1000.0)
        segment_data = data[current_sample:current_sample + num_samples]
        
        # Estimate frequency using zero crossings
        zero_crossings = np.where(np.diff(np.sign(segment_data)))[0]
        if len(zero_crossings) > 1:
            freq = (len(zero_crossings) / 2.0) / (duration / 1000.0)
        else:
            freq = 0
            
        print(f"{name:<15} | {current_sample * 1000.0 / sample_rate:<10.1f} | {freq:<10.1f}")
        current_sample += num_samples

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python analyze_vis.py <wav_file>")
    else:
        analyze_vis(sys.argv[1])
