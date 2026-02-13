# CUDA Parallel Image Processing Pipeline

This project demonstrates a GPU-accelerated image processing pipeline for Earth Observation (EO) data using CUDA and C++. It focuses on accelerating a computationally intensive imaging algorithm by offloading CPU-bound work to the GPU, while providing benchmarking and validation against a CPU baseline.

The project is designed to reflect real-world GPU acceleration workflows used in space and scientific computing environments.

---

## Project Objectives

- Design and implement parallel algorithms for GPUs
- Offload CPU-bound image processing to CUDA
- Compare CPU and GPU performance
- Validate numerical correctness
- Demonstrate familiarity with GPU architecture, memory management, and profiling concepts

---

## Pipeline Overview

1. **Data Loading**
   - A small Sentinel-1 Sigma0 VV tile is loaded from a binary file into host (CPU) memory.
   - Binary format is used to enable low-level, efficient memory transfers.

2. **CPU Baseline Processing**
   - A serial CPU implementation applies a logarithmic intensity transform:
     ```
     output = log(input + 1e-6) * 10
     ```
   - This serves as a reference for correctness and performance benchmarking.

3. **GPU Acceleration (CUDA)**
   - The same computation is implemented as a CUDA kernel.
   - Image pixels are processed in parallel using CUDA threads.
   - Data is explicitly transferred between host and device memory.

4. **Benchmarking**
   - Execution times for CPU and GPU paths are measured using high-resolution timers.
   - This allows comparison of serial vs parallel performance.

5. **Validation**
   - GPU output is compared against CPU results to ensure numerical correctness.

---

## Project Structure

cuda-parallel-image-processing/
│
├── README.md
├── CMakeLists.txt
│
├── src/
│ ├── main.cpp # Pipeline entry point
│ ├── cpu_baseline.cpp # Serial CPU implementation
│ ├── cpu_baseline.hpp
│ ├── cuda_kernel.cu # CUDA kernel and GPU offload logic
│ └── cuda_kernel.hpp
│
└── data/
└── sentinel_vv_tile.bin # Sentinel-1 VV tile (float32)


---

## Build System

The project uses **CMake** to configure and build a mixed C++ / CUDA codebase.

```bash
mkdir build
cd build
cmake ..
make
The resulting executable runs the full pipeline, including CPU baseline execution and GPU offload.
