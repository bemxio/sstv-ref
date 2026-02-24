# Technology Stack

## Core Languages
- **Python:** The primary programming language for all parsing, processing, and generation scripts within the repository (e.g., test image generation, PDF specification extraction).
- **Vanilla C:** The language used for implementing the SSTV encoders and decoders. Chosen for its maximum portability, allowing the codebase to be deployed on the widest variety of target architectures, including resource-constrained microcontrollers.

## Build System
- **Make:** Simple Makefiles are used for compiling the Vanilla C encoders and decoders.

## Key Libraries & Tools
- **docling (Python):** Utilized for extracting specifications and tabular data from the original SSTV PDF documents.
- **Pillow / PIL (Python):** Employed for generating standard test images (e.g., color bars) in PPM/PGM formats across supported resolutions.
- **Goertzel Algorithm (C):** A robust and efficient digital signal processing algorithm used in the decoder for precise frequency estimation within the SSTV spectrum.

## Data Formats
- **JSON:** Used for structured storage of the parsed SSTV mode specifications (`sstv_modes.json`), enabling programmatic access.
- **Markdown:** Used for human-readable documentation and tabular representation of the specifications.
- **PPM / PGM:** Standard image formats used for both source test patterns and decoded SSTV output.
- **WAV:** Standard audio format used for both generated and recorded SSTV signals.
