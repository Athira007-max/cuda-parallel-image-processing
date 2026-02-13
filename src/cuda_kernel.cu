#include <cuda_runtime.h>
#include <cmath>
#include <iostream>

// ------------------------------------------------------------
// CUDA kernel: one thread per pixel
// ------------------------------------------------------------
__global__ void gpu_process_kernel(
    const float* input,
    float* output,
    int num_elements
) {
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx < num_elements) {
        output[idx] = logf(input[idx] + 1e-6f) * 10.0f;
    }
}

// ------------------------------------------------------------
// Host function callable from main.cpp
// ------------------------------------------------------------
void gpu_process(
    const float* h_input,
    float* h_output,
    int num_elements
) {
    float* d_input = nullptr;
    float* d_output = nullptr;

    size_t bytes = num_elements * sizeof(float);

    // Allocate device memory
    cudaMalloc(&d_input, bytes);
    cudaMalloc(&d_output, bytes);

    // Copy data from CPU to GPU
    cudaMemcpy(d_input, h_input, bytes, cudaMemcpyHostToDevice);

    // Launch configuration
    int threads_per_block = 256;
    int blocks = (num_elements + threads_per_block - 1) / threads_per_block;

    // Launch kernel
    gpu_process_kernel<<<blocks, threads_per_block>>>(
        d_input, d_output, num_elements
    );

    // Wait for GPU to finish
    cudaDeviceSynchronize();

    // Copy result back to CPU
    cudaMemcpy(h_output, d_output, bytes, cudaMemcpyDeviceToHost);

    // Free GPU memory
    cudaFree(d_input);
    cudaFree(d_output);
}
