//当前prepared图片不符合yolov8n.onnx模型的输入要求，所以新增此hpp文件，用于转换格式
#pragma once
#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <stdexcept>
#include <vector>

inline std::vector<float> toRgbNchw(const cv::Mat& bgr) {
    if (bgr.empty() || bgr.type() != CV_8UC3) {
        throw std::invalid_argument("Expected a non-empty BGR uint8 image");
    }

    cv::Mat rgb;
    cv::cvtColor(bgr, rgb, cv::COLOR_BGR2RGB);
    cv::Mat normalized;
    rgb.convertTo(normalized, CV_32F, 1.0 / 255.0);

    const std::size_t planeSize = static_cast<std::size_t>(bgr.rows) * bgr.cols;
    std::vector<float> data(3 * planeSize);
    for (int y = 0; y < normalized.rows; ++y) {
        const auto* row = normalized.ptr<cv::Vec3f>(y);
        for (int x = 0; x < normalized.cols; ++x) {
            const std::size_t position = static_cast<std::size_t>(y) * normalized.cols + x;
            data[position] = row[x][0];
            data[planeSize + position] = row[x][1];
            data[2 * planeSize + position] = row[x][2];
        }
    }
    return data;
}
