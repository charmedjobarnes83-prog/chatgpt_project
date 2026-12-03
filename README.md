# 视频目标检测流水线：学习工程

**继续学习先看：[进度导航](进度导航.md)**（当前阶段、最近停靠点和下一步）。

最终目标：输入普通视频和预训练 YOLO 模型，输出带框视频；在结果正确的前提下比较单线程与多线程。

**当前只有 M0 视频读写基线，尚未接入 YOLO / ONNX Runtime，也没有实现多线程。**
这里是后续自己逐步实现的主工程。上级两个开源仓库用于阅读参考；阶段安排见 [规划](../规划.md)。

## 现在可以做什么

`video_baseline` 顺序读取本地视频，再以 MJPG 编码写出 AVI，打印帧数、解码/写入平均耗时与整体处理 FPS。
不依赖窗口，不按原视频帧率主动等待。不覆盖已有输出文件。FPS 是视频 I/O 基线，不能称为检测速度。

## Ubuntu / WSL 构建

以下安装命令由你在 Ubuntu 终端执行，本次没有自动安装系统依赖：

```bash
sudo apt update
sudo apt install build-essential cmake libopencv-dev
cd /mnt/d/zzx-project/c++/project/infer-pipeline
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/video_baseline assets/test.mp4 out/simple.avi
```

CMake 至少 3.22。当前日常流程不使用 CMakePresets.json；该文件保留备用。
第一句生成构建文件，第二句编译，第三句运行。修改源码后通常只需执行第二、三句。
重复运行请换一个输出名，例如 `out/simple-02.avi`，程序不覆盖已有文件。
帮助命令是 `./build/simple/video_baseline --help`。
simple 是构建目录名，不是 Release 构建类型；当前流程用于学习，正式性能测试时再显式配置 Release。
Windows 原生开发需另配同一编译器 ABI 的 OpenCV，不能混用 MSVC 和 MinGW 库。

可选的内存检查构建（后续再做，使用独立目录）：

```bash
cmake -S . -B build/debug-asan -DCMAKE_BUILD_TYPE=Debug -DENABLE_SANITIZERS=ON
cmake --build build/debug-asan
./build/debug-asan/video_baseline assets/test.mp4 out/baseline-asan.avi
```

## M0 验收

1. `--help` 成功；缺参数返回 2；无效视频路径返回 1。
2. 输出包含 `mode=video_io_baseline (NO inference)`，处理帧数大于 0。
3. 能播放输出，画面和尺寸正常、时长基本一致；允许有损编码导致像素差异。
4. 用同一输入输出路径、已有输出文件运行时，程序拒绝操作。
5. 换一个新输出路径跑 ASan 构建，检查自有代码问题。

限制：OpenCV 读帧失败不能可靠区分正常 EOF 与解码错误；写调用也不提供逐帧成功确认。
因此日志帧数不是独立的文件完整性证明，验收还要重新解码输出计数，并与已知正常输入核对。
本阶段未实现信号退出、模型、检测结果、性能报告脚本和单元测试；这些按规划逐步添加。

## 接下来读写代码的顺序

M0 运行正常后，当前小任务见 [M1-01：验证 ORT 环境](docs/M1-01-ORT.md)。先创建环境并打印库版本，再加载公开模型。

当前已推进到 [M1-02：加载公开模型并查看输入输出](docs/M1-02-model-info.md)，Agent 已验证，接下来由本人运行并学习。

2026-12-02 继续到 [M1-03：单图缩放与填充](docs/M1-03-image-prepare.md)：先保存可视化预览，尚未进行推理；最新停靠点见进度导航。

2026-12-03 当前为 [M1-04：模型输入数据转换](docs/M1-04-input-tensor.md)：image_prepare新增RGB、float32与NCHW转换和信息打印，尚未调用ORT推理。

1. 读 `src/main.cpp`：参数检查 → VideoCapture → 循环 → VideoWriter → 计时。
2. 先接单张图片的 ORT CPU 推理，验证预处理和检测框，再放进视频循环。
3. 重复稳定后抽取 Detector，保留真正的顺序版本作为基线。
4. 最后才引入固定 worker 和队列；不要同时生成整套架构。

## 验证状态

用户已反馈：原 release 流程安装、构建和运行完成，输出视频能正常播放，帧数及速度统计正常。
这确认了视频读写冒烟结果，不代表 M0 全部错误路径和内存检查已通过；YOLO 尚未实现。
本次仅将日常命令改成 build/simple 流程，没有重新执行编译或运行验收。
