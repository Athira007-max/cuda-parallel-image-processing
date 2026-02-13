cmake_minimum_required(VERSION 3.18)

# ------------------------------------------------------------
# Project definition
# ------------------------------------------------------------
project(cuda_parallel_image_processing
        LANGUAGES CXX CUDA)

# ------------------------------------------------------------
# C++ / CUDA standards
# ------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CUDA_STANDARD 14)

# ------------------------------------------------------------
# Source files
# ------------------------------------------------------------
set(SOURCES
    src/main.cpp
    src/cpu_baseline.cpp
    src/cuda_kernel.cu
)

# ------------------------------------------------------------
# Executable
# ------------------------------------------------------------
add_executable(gpu_pipeline ${SOURCES})

# ------------------------------------------------------------
# Enable CUDA separable compilation
# ------------------------------------------------------------
set_target_properties(gpu_pipeline PROPERTIES
    CUDA_SEPARABLE_COMPILATION ON
)

# ------------------------------------------------------------
# Include directories
# ------------------------------------------------------------
target_include_directories(gpu_pipeline PRIVATE src)
