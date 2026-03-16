// main.cpp
#include "MandelbrotGPU.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

int main() {
    int width = 512;
    int height = 512;
    int maxIter = 500;
    int frames = 180;          // slower, smooth zoom
    int fps = 12;

    MandelbrotGPU mandelbrot(width, height, maxIter);

    float centerX = -0.743643887037158f;
    float centerY = 0.13182590420533f;
    float initialScale = 4.0f;
    float finalScale = 0.0005f;

    // Temporary frame filenames
    std::vector<cv::Mat> frameList;

    for (int i = 0; i < frames; ++i) {
        float scale = initialScale * pow(finalScale/initialScale, float(i)/(frames-1));
        std::vector<int> pixels = mandelbrot.compute(centerX, centerY, scale);

        cv::Mat img(height, width, CV_8UC1);
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                img.at<uchar>(y, x) = uint8_t(pixels[y*width + x] * 255 / maxIter);

        cv::Mat colorImg;
        cv::applyColorMap(img, colorImg, cv::COLORMAP_INFERNO);
        frameList.push_back(colorImg);

        std::cout << "Generated frame " << i+1 << "/" << frames << std::endl;
    }

    // Save video with H.264 / YUV420p
    cv::VideoWriter video("mandelbrot_zoom.mp4",
                          cv::VideoWriter::fourcc('a','v','c','1'),
                          fps, cv::Size(width, height));

    for (auto &frame : frameList) {
        video.write(frame);
    }

    video.release();
    std::cout << "Video saved as mandelbrot_zoom.mp4" << std::endl;

    return 0;
}