# Technology Stack

## Core Languages
- **Python:** The primary programming language for all parsing, processing, and generation scripts within the repository (e.g., test image generation, PDF specification extraction).
- **Vanilla C:** The language used for implementing the SSTV encoders and decoders. Chosen for its maximum portability, allowing the codebase to be deployed on the widest variety of target architectures, including resource-constrained microcontrollers.

## Build System
- **Make:** Simple Makefiles are used for compiling the Vanilla C encoders and decoders.

## Key Libraries & Tools
- **docling (Python):** Utilized for extracting specifications and tabular data from the original SSTV PDF documents.
- **Pillow / PIL (Python):** Employed for generating standard test images (e.g., color bars) in PPM/PGM formats across supported resolutions.

## Data Formats
- **JSON:** Used for structured storage of the parsed SSTV mode specifications (`sstv_modes.json`), enabling programmatic access.
- **Markdown:** Used for human-readable documentation and tabular representation of the specifications.
- **PPM / PGM:** Standard image formats used for the generated test patterns (color and grayscale respectively).
- **WAV:** Standard audio format used for the generated SSTV signals.