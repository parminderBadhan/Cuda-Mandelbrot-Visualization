// MandelbrotKernel.cu
#include <cuda_runtime.h>
#include <stdio.h>

__global__ void mandelbrotKernel(int *output, int width, int height, int max_iter,
                                 float center_x, float center_y, float scale) {
    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x >= width || y >= height) return;

    float real = (x - width / 2.0f) * scale / width + center_x;
    float imag = (y - height / 2.0f) * scale / width + center_y;

    float zr = 0.0f, zi = 0.0f;
    int iter = 0;

    while (zr*zr + zi*zi <= 4.0f && iter < max_iter) {
        float temp = zr*zr - zi*zi + real;
        zi = 2.0f * zr * zi + imag;
        zr = temp;
        iter++;
    }

    output[y * width + x] = iter;
}

extern "C"
void computeMandelbrot(int *output, int width, int height, int max_iter,
                       float center_x, float center_y, float scale) {
    int *d_output;
    cudaMalloc(&d_output, width*height*sizeof(int));

    dim3 threads(16,16);
    dim3 blocks((width+15)/16, (height+15)/16);

    mandelbrotKernel<<<blocks, threads>>>(d_output, width, height, max_iter, center_x, center_y, scale);
    cudaDeviceSynchronize();

    cudaMemcpy(output, d_output, width*height*sizeof(int), cudaMemcpyDeviceToHost);
    cudaFree(d_output);
}