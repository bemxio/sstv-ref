# Specification: Martin M1 Encoder

## Overview
Implement a Vanilla C command-line tool that encodes a standard PPM image (320x256) into a Martin M1 SSTV audio signal (WAV format). The project will use a simple Make build system.

## Requirements
- Language: Vanilla C
- Build System: Make
- Input: PPM Image (320x256)
- Output: WAV Audio File containing the Martin M1 SSTV signal
- Modules:
  - PPM Parser
  - WAV Exporter
  - SSTV Encoder (Martin M1 timings)
  - VIS Header Generator (Standard SSTV header)