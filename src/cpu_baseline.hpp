#ifndef CPU_BASELINE_HPP
#define CPU_BASELINE_HPP

#include <vector>

// ------------------------------------------------------------
// CPU reference implementation of image processing
// ------------------------------------------------------------
void cpu_process(
    const std::vector<float>& input,
    std::vector<float>& output,
    int rows,
    int cols
);

#endif
