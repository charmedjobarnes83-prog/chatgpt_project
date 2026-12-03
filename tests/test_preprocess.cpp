#include "preprocess.hpp"
#include <array>
#include <cmath>
#include <iostream>

int main() {
    cv::Mat storage(2, 4, CV_8UC3, cv::Scalar(0, 0, 0));
    cv::Mat image = storage(cv::Rect(1, 0, 2, 2));
    image.at<cv::Vec3b>(0, 0) = {0, 0, 255};
    image.at<cv::Vec3b>(0, 1) = {0, 255, 0};
    image.at<cv::Vec3b>(1, 0) = {255, 0, 0};
    image.at<cv::Vec3b>(1, 1) = {64, 128, 192};
    const auto actual = toRgbNchw(image);
    const std::array<float, 12> expected = {
        1, 0, 0, 192.f / 255,
        0, 1, 0, 128.f / 255,
        0, 0, 1, 64.f / 255
    };
    if (actual.size() != expected.size()) return 1;
    for (std::size_t i = 0; i < actual.size(); ++i) {
        if (std::abs(actual[i] - expected[i]) > 1e-6f) {
            std::cerr << "RGB / normalization / planar offset mismatch at " << i << '\n';
            return 1;
        }
    }
    if (image.at<cv::Vec3b>(0, 0) != cv::Vec3b(0, 0, 255)) return 1;
    for (const auto& invalid : {cv::Mat(), cv::Mat(1, 1, CV_8UC1)}) {
        try {
            toRgbNchw(invalid);
            return 1;
        } catch (const std::invalid_argument&) {
        }
    }
    std::cout << "Known RGB values, normalization, CHW offsets and invalid inputs passed\n";
}
