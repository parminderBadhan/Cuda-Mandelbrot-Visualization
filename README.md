# Mandelbrot Visualization

GPU-accelerated Mandelbrot set zoom renderer using CUDA and OpenCV.

## What it does
Renders a smooth zoom animation into the Mandelbrot set — 180 frames at 12 FPS — and outputs a playable `mandelbrot_zoom.mp4` (H.264, YUV420p).

## Requirements
- NVIDIA GPU with CUDA support
- CUDA Toolkit
- OpenCV (with pkg-config)

## Project Structure
```
/MandelbrotZoomProject
├── MandelbrotKernel.cu
├── MandelbrotGPU.h
├── MandelbrotGPU.cpp
├── main.cpp
└── mandelbrot_zoom.mp4  (generated after running)
```

## Compile
Make sure CUDA Toolkit and OpenCV are installed, then run:
```
nvcc -std=c++14 MandelbrotKernel.cu MandelbrotGPU.cpp main.cpp -o MandelbrotZoom `pkg-config --cflags --libs opencv4`
```
This produces the executable `./MandelbrotZoom`.

## Run
```
./MandelbrotZoom
```

This will:
- Generate `frame_000.png` … `frame_179.png`
- Combine all frames into `mandelbrot_zoom.mp4` — playable in any media player or browser
