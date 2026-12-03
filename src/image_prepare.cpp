#include <opencv2/core.hpp>
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include "preprocess.hpp"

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
        const cv::Mat image = cv::imread(argv[1], cv::IMREAD_COLOR);//cv::imread() 读取并解码图片，返回一个 cv::Mat，保存在 image 中
        if (image.empty()) {
            throw std::runtime_error("Cannot read input image");
        }

        const int targetWidth = 640;
        const int targetHeight = 480;
        const double scale = std::min(targetWidth / static_cast<double>(image.cols),
                                      targetHeight / static_cast<double>(image.rows));//取较小值，求出将图片等比例缩放的系数，以便放入640 * 480的画布中
        const int resizedWidth = std::clamp(static_cast<int>(std::round(image.cols * scale)), 1, targetWidth);
        const int resizedHeight = std::clamp(static_cast<int>(std::round(image.rows * scale)), 1, targetHeight);
        //std::round():四舍五入  std::clamp(x,1,100):将x范围限制在1到100(小于1返回1，大于100返回100)  static_cast<int>():将括号内类型转为int类型
        cv::Mat resized;
        cv::resize(image, resized, cv::Size(resizedWidth, resizedHeight), 0, 0, cv::INTER_LINEAR);//执行缩放操作，将新照片结果放入resized中

        const int left = (targetWidth - resizedWidth) / 2;
        const int right = targetWidth - resizedWidth - left;
        const int top = (targetHeight - resizedHeight) / 2;
        const int bottom = targetHeight - resizedHeight - top;
        //计算上下左右需要补充灰边的像素
        //right和bottom 这样算的目的是排除奇数的干扰。如：640-359=281 left=281/2=140 right=640-359-140=141

        cv::Mat prepared;
        cv::copyMakeBorder(resized, prepared, top, bottom, left, right,
                           cv::BORDER_CONSTANT, cv::Scalar(100, 124, 114));
        //cv::copyMakeBorder() 作用：在原图像周围添加边框，形成新的图像。参数：原图像、目标图像、上边框宽度、下边框宽度、左边框宽度、右边框宽度、边框类型、边框颜色
        //即补齐图片

        const auto inputData = toRgbNchw(prepared);
        const auto range = std::minmax_element(inputData.begin(), inputData.end());
        std::cout << "tensor_shape=[1,3," << prepared.rows << ',' << prepared.cols << "]\n"
                  << "tensor_type=float32\n"
                  << "tensor_order=RGB NCHW\n"
                  << "tensor_elements=" << inputData.size() << '\n'
                  << "tensor_range=[" << *range.first << ',' << *range.second << "]\n";

        if (output.has_parent_path()) {
            std::filesystem::create_directories(output.parent_path());
        }
        //在输入路径out/prepare.png中检查是否存在父目录，如果不存在则创建父目录

        if (!cv::imwrite(output.string(), prepared)) {
            throw std::runtime_error("Cannot save prepared image");
        }
        //cv::imwrite() 将prepared保存为png格式(取决于输出路径中写的后缀prepare.png)，路径为output，output.string()仅用来将路径改为string，返回bool判断是否成功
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
/*
检查参数和路径
    ↓
读取图片
    ↓
计算比例并缩放
    ↓
填充灰边
    ↓
保存图片
    ↓
打印结果并结束
*/
