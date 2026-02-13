# CUDA-Accelerated Sentinel-1 Image Processing Pipeline

## Overview
This project demonstrates a CPU-to-GPU accelerated image-processing pipeline
designed for large-scale Earth Observation (EO) imagery such as Sentinel-1
Sigma0 VV backscatter data.

The goal is to offload a CPU-bound pixel-wise computation to the GPU using CUDA,
measure performance improvements, and validate numerical correctness.

## Pipeline Architecture
1. Load a pre-processed Sentinel-1 tile (float32)
2. Execute a serial CPU baseline (reference)
3. Offload the same computation to the GPU using CUDA
4. Benchmark CPU vs GPU execution time
5. Validate GPU output against CPU reference

## CPU Baseline
- Implemented as a serial reference in C++
- Used for correctness validation
- Establishes baseline performance

## GPU Acceleration
- Custom CUDA kernel
- One thread per pixel
- Explicit host-to-device and device-to-host memory transfers
- Kernel launch configured with blocks and threads
- Synchronization for correctness and timing

## Parallel Algorithm
For each pixel:

output = log(input + 1e-6) * 10

This operation is embarrassingly parallel and well-suited for GPU execution.

## Validation
GPU output is compared against CPU output using maximum absolute difference
to ensure numerical correctness within floating-point tolerance.

## Tiling Strategy
Large rasters are processed as tiles to:
- Fit within GPU memory
- Enable scalable processing
- Support future multi-GPU execution

## Toolchain Notes
- CPU pipeline compiled with standard C++ toolchain
- CUDA kernel designed for Linux-based CUDA environments
- On Windows, newer MSVC toolchains can cause CUDA front-end instability;
  the code is intended to compile cleanly on Linux systems with supported
  CUDA + GCC toolchains.

## Future Extensions
- Multi-GPU execution
- Overlapping data transfer and computation (CUDA streams)
- Integration with Nsight profiling tools
- Larger tile sizes and end-to-end raster processing

## Skills Demonstrated
- C++ systems programming
- CUDA GPU programming
- Parallel algorithm design
- Performance benchmarking
- Numerical validation
- EO data processing concepts