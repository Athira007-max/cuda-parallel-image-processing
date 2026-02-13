// #ifndef CUDA_KERNEL_HPP
// #define CUDA_KERNEL_HPP

#pragma once

// #include <vector>

// // ------------------------------------------------------------
// // GPU wrapper function (called from CPU code)
// // ------------------------------------------------------------
// // This function:
// // - allocates GPU memory
// // - copies data CPU -> GPU
// // - launches CUDA kernel
// // - copies results GPU -> CPU
// //
// void gpu_process(
//     const std::vector<float>& input,
//     std::vector<float>& output,
//     int rows,
//     int cols
// );

// #endif



// ------------------------------------------------------------
// GPU processing entry point (host-side function)
// ------------------------------------------------------------
void gpu_process(
    const float* h_input,
    float* h_output,
    int num_elements
);
