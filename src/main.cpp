#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>

#include "cpu_baseline.hpp"
#include "cuda_kernel.hpp"

// ------------------------------------------------------------
// Helper function to load a binary Sentinel tile into memory
// ------------------------------------------------------------
bool load_binary_tile(
    const std::string& filename,
    std::vector<float>& data,
    int expected_elements
) {
    std::ifstream file(filename, std::ios::binary);

    if (!file) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return false;
    }

    data.resize(expected_elements);
    file.read(reinterpret_cast<char*>(data.data()),
              expected_elements * sizeof(float));

    return true;
}

// ------------------------------------------------------------
// Main pipeline entry point
// ------------------------------------------------------------
int main() {

    // -------------------------------
    // 1. Define image dimensions
    // -------------------------------
    const int rows = 2048;
    const int cols = 2048;
    const int num_elements = rows * cols;

    // -------------------------------
    // 2. Allocate host (CPU) memory
    // -------------------------------
    std::vector<float> input(num_elements);
    std::vector<float> cpu_output(num_elements);
    std::vector<float> gpu_output(num_elements);

    // -------------------------------
    // 3. Load Sentinel tile
    // -------------------------------
    if (!load_binary_tile("data/sentinel_vv_tile.bin",
                          input,
                          num_elements)) {
        return -1;
    }

    // -------------------------------
    // 4. Run CPU baseline (reference)
    // -------------------------------
    auto cpu_start = std::chrono::high_resolution_clock::now();

    cpu_process(input, cpu_output, rows, cols);

    auto cpu_end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> cpu_time = cpu_end - cpu_start;

    std::cout << "CPU baseline time: "
              << cpu_time.count()
              << " seconds" << std::endl;

    // -------------------------------
    // 5. GPU offload will go here
    // -------------------------------
    // std::cout << "GPU acceleration step will be added next."
              // << std::endl;

    // -------------------------------
// 5. GPU offload
// -------------------------------
auto gpu_start = std::chrono::high_resolution_clock::now();

gpu_process(
    input.data(),       // CPU → GPU input
    gpu_output.data(),  // GPU → CPU output
    num_elements
);

auto gpu_end = std::chrono::high_resolution_clock::now();
std::chrono::duration<double> gpu_time = gpu_end - gpu_start;

std::cout << "GPU execution time: "
          << gpu_time.count()
          << " seconds" << std::endl;
          
// -------------------------------
// 6. Validate GPU vs CPU results
// -------------------------------
float max_diff = 0.0f;

for (int i = 0; i < num_elements; ++i) {
    float diff = std::abs(cpu_output[i] - gpu_output[i]);
    if (diff > max_diff) {
        max_diff = diff;
    }
}

std::cout << "Max CPU-GPU difference: "
          << max_diff << std::endl;
          

    return 0;
}
