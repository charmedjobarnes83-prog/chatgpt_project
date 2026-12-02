#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "Usage: image_prepare INPUT_IMAGE OUTPUT.png\n";
        return 2;
    }
    try {
        const std::filesystem::path output = argv[2];
        if (output.extension() != ".png") {
            throw std::runtime_error("Output must use .png");
        }
        if (std::filesystem::exists(output)) {
            throw std::runtime_error("Output already exists; choose a new path");
        }
        const cv::Mat image = cv::imread(argv[1], cv::IMREAD_COLOR);
        if (image.empty()) {
            throw std::runtime_error("Cannot read input image");
        }

        const int targetWidth = 640;
        const int targetHeight = 480;
        const double scale = std::min(targetWidth / static_cast<double>(image.cols),
                                      targetHeight / static_cast<double>(image.rows));
        const int resizedWidth = std::clamp(static_cast<int>(std::round(image.cols * scale)), 1, targetWidth);
        const int resizedHeight = std::clamp(static_cast<int>(std::round(image.rows * scale)), 1, targetHeight);
        cv::Mat resized;
        cv::resize(image, resized, cv::Size(resizedWidth, resizedHeight), 0, 0, cv::INTER_LINEAR);

        const int left = (targetWidth - resizedWidth) / 2;
        const int right = targetWidth - resizedWidth - left;
        const int top = (targetHeight - resizedHeight) / 2;
        const int bottom = targetHeight - resizedHeight - top;
        cv::Mat prepared;
        cv::copyMakeBorder(resized, prepared, top, bottom, left, right,
                           cv::BORDER_CONSTANT, cv::Scalar(114, 114, 114));

        if (output.has_parent_path()) {
            std::filesystem::create_directories(output.parent_path());
        }
        if (!cv::imwrite(output.string(), prepared)) {
            throw std::runtime_error("Cannot save prepared image");
        }
        std::cout << "original=" << image.cols << 'x' << image.rows << '\n'
                  << "resized=" << resizedWidth << 'x' << resizedHeight << '\n'
                  << "scale=" << scale << '\n'
                  << "padding(left,right,top,bottom)=" << left << ',' << right
                  << ',' << top << ',' << bottom << '\n'
                  << "prepared=" << prepared.cols << 'x' << prepared.rows << '\n'
                  << "output=" << output.string() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Image error: " << error.what() << '\n';
        return 1;
    }
}

/*
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/image_prepare assets/test.jpg out/prepare.png
*/