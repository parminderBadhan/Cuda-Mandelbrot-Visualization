// MandelbrotGPU.cpp
#include "MandelbrotGPU.h"
#include <vector>
#include <iostream>

// Declare CUDA function
extern "C" void computeMandelbrot(int *output, int width, int height, int max_iter,
                                  float center_x, float center_y, float scale);

MandelbrotGPU::MandelbrotGPU(int width, int height, int maxIter)
    : width(width), height(height), maxIter(maxIter) {}

MandelbrotGPU::~MandelbrotGPU() {}

std::vector<int> MandelbrotGPU::compute(float centerX, float centerY, float scale) {
    std::vector<int> output(width*height, 0);
    computeMandelbrot(output.data(), width, height, maxIter, centerX, centerY, scale);
    return output;
}