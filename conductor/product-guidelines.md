# Product Guidelines

## Design Principles
- **Accuracy Above All:** SSTV encoding requires precise timing and synchronization. Algorithms and generated outputs must prioritize correctness over speed.
- **Reproducibility:** Test images, waveforms, and parsed specifications must be deterministically reproducible from the source scripts.
- **Simplicity:** Keep CLI tools intuitive and focused. A single command should perform a single well-defined action (e.g., generate a test pattern, parse a PDF).

## Prose & Documentation Style
- **Technical & Direct:** Documentation should be straightforward, using precise terminology (e.g., "sync pulse", "porch", "VIS code").
- **Clear Examples:** CLI documentation must include concrete usage examples with standard inputs and expected outputs.
- **Source Attribution:** Whenever referencing SSTV timings or behavior, explicitly cite the original documentation (e.g., `sstv_04.pdf`) and the relevant page or section.

## User Experience (UX)
- **Informative Output:** CLI tools should provide meaningful progress indicators and clear error messages, especially when parsing complex documents or generating large datasets.
- **Sensible Defaults:** Tools should default to the most common formats (e.g., Martin M1, 320x256 resolution) but allow explicit overrides via arguments.
- **Fail Fast:** If an unsupported format or invalid input is provided, the tool should fail immediately with a descriptive error rather than producing invalid data.