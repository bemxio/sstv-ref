# VIS Code Encoding Specification

The Vertical Interval Signaling (VIS) code is used for automatic mode recognition by SSTV receivers. It is transmitted before the image data.

## VIS Header Structure

A standard VIS transmission consists of a leader tone, a break, and a digital code block.

| Component | Frequency (Hz) | Duration (ms) | Description |
| :--- | :--- | :--- | :--- |
| **Leader Tone** | 1900 | 300 | Calibration/Alert tone |
| **Break** | 1200 | 10 | Sync pulse |
| **Leader Tone** | 1900 | 300 | Calibration tone |
| **Start Bit** | 1200 | 30 | Indicates start of digital data |
| **Data Bits (7)** | 1100 (1) / 1300 (0) | 30 each | Mode identifier (LSB first) |
| **Parity Bit** | 1100 (1) / 1300 (0) | 30 | Even parity for the 7 data bits |
| **Stop Bit** | 1200 | 30 | Indicates end of digital data |

## VIS Code for Martin M1

- **Mode ID:** 44 (decimal)
- **Binary (7-bit):** `0101100`
- **LSB First:** `0, 0, 1, 1, 0, 1, 0`
- **Even Parity:** The bits `0101100` contain three `1`s. To achieve even parity, the parity bit must be `1`.
- **Full 8-bit sequence (LSB first):** `0, 0, 1, 1, 0, 1, 0, 1`

## Bit Modulation

- **Modulation Speed:** 33.3 baud (30 ms per bit).
- **Logical 0:** 1300 Hz.
- **Logical 1:** 1100 Hz.
- **Start/Stop/Sync:** 1200 Hz.

## Implementation Notes

The total duration of the VIS header (excluding the calibration grayscale header sometimes found in Robot/Martin modes) is:
`300 + 10 + 300 + 30 + (8 * 30) + 30 = 910 ms`.

The VIS code is often followed by the actual image scan lines. Some modes (like Martin) may include a "gradation grayscale" or "header" before the first scan line, but the VIS code itself is the primary synchronization mechanism.
