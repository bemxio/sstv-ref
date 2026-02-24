# sstv-ref: Slow Scan Television Reference and Testing Collection

## Project Overview
`sstv-ref` is a project dedicated to the implementation and testing of various Slow Scan Television (SSTV) formats used in amateur radio. It aims to provide a collection of reference documentation, test data, and eventually, code for encoding and decoding SSTV signals.

### Supported Modes (Planned/In-Progress)
- **Martin:** Martin M
- **Scottie:** S1, S2, and S3
- **Robot:** 24, 36, and 72
- **PD Modes:** Various PD modes

## Project Scope
- **Supported Modes:** This project explicitly supports ONLY the SSTV modes listed in `docs/supported.md`. All implementation, testing, and documentation efforts should prioritize these formats (Martin, Scottie, Robot Color/B&W, and PD) and ignore more obscure or undocumented modes.

## Key Files and Directories
- `README.md`: Provides a high-level overview of the project and the modes it aims to support.
- `docs/`: Contains technical documentation and specifications.
    - `sstv_04.pdf`: Primary reference document for SSTV mode specifications.
    - `sstv_05.pdf`: Additional reference with comprehensive VIS code tables.
    - `supported.md`: Defines the specific SSTV modes this project aims to support.
    - `sstv_modes.md`: A human-readable summary table of all extracted SSTV mode specifications.
    - `sstv_modes.json`: Structured data of all SSTV mode specifications for programmatic use.
- `scripts/`: Utility scripts for the project.
    - `extract_sstv_specs.py`: Python script using `docling` to extract mode information from the PDF.
    - `generate_test_images.py`: Generates standard test patterns in PPM/PGM formats for all supported resolutions.
- `inputs/`: Contains sample data for testing purposes.
    - `color_bar.ppm`: A standard color bar test image.
    - `test_<width>x<height>.ppm`: Generated color bar test images for each supported color mode resolution.
    - `test_<width>x<height>.pgm`: Generated grayscale bar test images for each supported B&W mode resolution.
- `GEMINI.md`: This file, providing context and instructions for AI agents working on this project.

## Usage
Currently, the project serves as a reference repository.
- **Reference:** Use `docs/sstv_04.pdf` to understand the timing, synchronization, and encoding details of different SSTV modes.
- **Testing:** Use the images in `inputs/` (like `color_bar.ppm`) as source material for SSTV encoding tests.

## Development Status
This project is a work in progress. Future stages will likely include:
- Implementation of encoders for various modes.
- Sample audio output (WAV files) for reference.
- Decoder implementation and validation tools.
