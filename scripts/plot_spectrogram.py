import matplotlib.pyplot as plt
from scipy.io import wavfile
import numpy as np
import sys

def plot_spectrogram(filename, output_png):
    sample_rate, data = wavfile.read(filename)
    if data.dtype == np.int16:
        data = data.astype(np.float32) / 32767.0
    
    # Take first 1 second
    data = data[:sample_rate]
    
    plt.figure(figsize=(15, 8))
    plt.specgram(data, Fs=sample_rate, NFFT=1024, noverlap=512, cmap='viridis')
    
    # VIS segments (ms)
    # 0, 300, 310, 610, 640, 670, 700, 730, 760, 790, 820, 850, 880, 910
    transitions = [0, 300, 310, 610, 640, 670, 700, 730, 760, 790, 820, 850, 880, 910]
    labels = ["Leader", "Break", "Leader2", "Start", "B0", "B1", "B2", "B3", "B4", "B5", "B6", "Parity", "Stop", "End"]
    
    for t in transitions:
        plt.axvline(x=t/1000.0, color='r', linestyle='--', alpha=0.5)
        
    for i, label in enumerate(labels[:-1]):
        mid_point = (transitions[i] + transitions[i+1]) / 2000.0
        plt.text(mid_point, 2400, label, color='white', rotation=90, ha='center', fontsize=8)

    plt.title(f"Spectrogram of {filename} with VIS Markers")
    plt.xlabel("Time (s)")
    plt.ylabel("Frequency (Hz)")
    plt.ylim(800, 2500)
    plt.colorbar(label="Intensity (dB)")
    plt.savefig(output_png)
    print(f"Spectrogram saved to {output_png}")

if __name__ == "__main__":
    if len(sys.argv) < 3:
        print("Usage: python plot_spectrogram.py <wav_file> <output_png>")
    else:
        plot_spectrogram(sys.argv[1], sys.argv[2])
