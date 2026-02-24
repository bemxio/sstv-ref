# Specification: Fix VIS Header Leader Timings

## Overview
The current VIS header implementation uses a 300ms leader pulse followed by a 10ms break and a 100ms leader pulse. This is incorrect. The standard VIS header should have TWO leader pulses, EACH being 300ms long, separated by a 10ms break.

## Requirements
- Update `docs/vis_encoding.md` to reflect the correct timings.
- Update `src/vis.c` to use two 300ms leader pulses.
- Update `tests/test_vis.c` to verify the new duration.
- Update `scripts/analyze_vis.py` and `scripts/plot_spectrogram.py` to match the new timings.
- Verify the fix with updated tests and spectrogram.
