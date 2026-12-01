// M0: video I/O baseline. No model inference or worker threads yet.
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

#include <chrono>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using Clock = std::chrono::steady_clock;//定义别名，类似define。后续Clock代表std::chrono::steady_clock
double milliseconds(Clock::duration elapsed) {//把传入的时间数据改成毫秒为单位的double
    std::chrono::duration<double, std::milli> ms(elapsed);
    return ms.count();
}

int run(const std::filesystem::path& input, const std::filesystem::path& output) {  
    if (!std::filesystem::is_regular_file(input)) {//输入是不是普通文件？
        throw std::runtime_error("Input video does not exist");
    }
    // Reject identical paths, including an existing hard link or symlink.
    if ((std::filesystem::exists(output) && std::filesystem::equivalent(input, output)) ||
        std::filesystem::weakly_canonical(input) == std::filesystem::weakly_canonical(output)) {//输入输出是不是同一个文件？|| 左右都是判断这个的，只是形式不同
        throw std::runtime_error("Input and output must be different files");
    }
    if (std::filesystem::exists(output)) {//输出文件是否已存在？
        throw std::runtime_error("Output already exists; choose a new output path");
    }   
    if (output.extension() != ".avi") {//输出是否使用 .avi 扩展名？
        throw std::runtime_error("M0 output must use .avi (MJPG codec)");
    }
    cv::VideoCapture capture(input.string());//input是一个std::filesystem::path的变量，input.string()可以将其转为string类型变量
    //等价std::string filename = input.string(); cv::VideoCapture capture(filename);
    if (!capture.isOpened()) {//判断是否成功打开，并返回一个bool
        throw std::runtime_error("Cannot open input video; check path and decoder");
    }
    const double fps = capture.get(cv::CAP_PROP_FPS);//获取原视频帧率
    
    if (!std::isfinite(fps) || fps <= 0) {
        throw std::runtime_error("Input has invalid FPS; use a normal local video file");
    }
    if (output.has_parent_path()) {
        std::filesystem::create_directories(output.parent_path());
    }
    cv::VideoWriter writer;//输出视频的对象
    cv::Mat frame;//保存当前帧图片  
    std::uint64_t count = 0;
    double decodeMs = 0, writeMs = 0;
    const auto start = Clock::now();//记录总计时起点
    while (true) {
        const auto readStart = Clock::now();
        const bool ok = capture.read(frame);//read(frame) 会读取并解码下一帧，将图片放进 frame，返回bool判断是否成功
        decodeMs += milliseconds(Clock::now() - readStart);
        if (!ok || frame.empty()) {
            break; // VideoCapture does not reliably distinguish EOF from decode failure.
        }
        if (!writer.isOpened()) {
            std::cout << frame.cols << "x" << frame.rows << std::endl;
            if (!writer.open(output.string(), cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
                             fps, frame.size())) {
                throw std::runtime_error("Cannot open output writer; check MJPG codec");
            }
        }//write.open()内部参数 ：保存路径(改为string类型)、编码方式(MJPG)、播放帧率(原视频帧率)、图片尺寸
        //这一段：(!writer.isOpened()) 表示输出视频还没打开    (!writer.open(路径，编码，帧率，尺寸))表示打开失败，进入循环报错
        const auto writeStart = Clock::now();
        writer.write(frame);
        writeMs += milliseconds(Clock::now() - writeStart);
        ++count;
        if(count % 100 == 0){
            std::cout << "已处理帧数：" << count << std::endl;
        }
    }
    writer.release(); // 让输出视频完成收尾，释放写入资源。
    const double elapsedMs = milliseconds(Clock::now() - start);//总计时
    if (count == 0) {
        throw std::runtime_error("No frames decoded; check input video");
    }
    std::cout << std::fixed << std::setprecision(3)
              << "mode=video_io_baseline (NO inference)\n"
              << "decoded_written_frames=" << count << '\n'
              << "source_fps=" << fps << '\n'
              << "elapsed_ms=" << elapsedMs << '\n'
              << "processing_fps=" << (elapsedMs > 0 ? count * 1000.0 / elapsedMs : 0) << '\n' //处理帧数 ÷ 处理秒数   FPS=count/(elapsedMs/1000.0);
              << "avg_decode_ms=" << decodeMs / count << '\n'
              << "avg_write_call_ms=" << writeMs / count << '\n'
              << "output=" << output.string() << '\n';
    return 0;
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--help") {
        std::cout << "Usage: video_baseline INPUT_VIDEO OUTPUT.avi\n"
                  << "Copies decoded frames to MJPG video and measures I/O. No YOLO yet.\n";
        return 0;
    }
    if (argc != 3) {
        std::cerr << "Usage: video_baseline INPUT_VIDEO OUTPUT.avi\n";
        return 2;
    }
    try {
        return run(argv[1], argv[2]);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
