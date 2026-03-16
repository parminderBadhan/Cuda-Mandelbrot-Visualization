// MandelbrotGPU.h
#pragma once
#include <vector>

class MandelbrotGPU {
public:
    MandelbrotGPU(int width, int height, int maxIter);
    ~MandelbrotGPU();

    std::vector<int> compute(float centerX, float centerY, float scale);

private:
    int width, height, maxIter;
};