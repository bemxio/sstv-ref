# Implementation Plan - Fix VIS Header Leader Timings

## Phase 1: Documentation and Test Updates [checkpoint: 4a31fa8]
- [x] Task: Update docs/vis_encoding.md with correct leader timings 3cb43fc
- [x] Task: Update tests/test_vis.c to expect new duration (910ms total) 7c9216a
- [x] Task: Update scripts/analyze_vis.py and scripts/plot_spectrogram.py 6c36974
- [x] Task: Conductor - User Manual Verification 'Phase 1: Documentation and Test Updates' (Protocol in workflow.md) 4a31fa8

## Phase 2: Implementation and Verification [checkpoint: e669983]
- [x] Task: Update src/vis.c with two 300ms leader pulses c1cbd6e
- [x] Task: Run automated tests and verify fix 9c2cff3
- [x] Task: Generate and inspect marked spectrogram 0c760a7
- [x] Task: Conductor - User Manual Verification 'Phase 2: Implementation and Verification' (Protocol in workflow.md) e669983
