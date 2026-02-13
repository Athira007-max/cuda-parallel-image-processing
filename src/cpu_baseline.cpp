#include "cpu_baseline.hpp"
#include <cmath> // std::log

// ------------------------------------------------------------
// Serial CPU reference implementation
// ------------------------------------------------------------
void cpu_process(
    const std::vector<float>& input,
    std::vector<float>& output,
    int rows,
    int cols
) {
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {

            // Convert 2D index to 1D
            int idx = r * cols + c;

            // Read input pixel
            float pixel = input[idx];

            // Log-intensity transformation
            output[idx] = std::log(pixel + 1e-6f) * 10.0f;
        }
    }
}
