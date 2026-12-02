# M1-01：先验证 C++ 能调用 ORT

本小步只安装 CPU 本地库、创建运行环境并打印版本，不加载 YOLO、不处理图片。
ORT 即 ONNX Runtime，用于后续执行 ONNX 模型。此处固定 1.22.0 是为了复现，不表示最新版。

在 Ubuntu 终端进入 infer-pipeline，然后执行：

```bash
python3 scripts/setup_ort.py
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/ort_check
```

预期：

```text
ONNX Runtime version: 1.22.0
ORT environment created successfully
```

安装脚本从微软官方 NuGet CPU 包中取出 Linux x64 头文件和动态库，放在 deps/onnxruntime。
不安装 .NET，不需要 CUDA，不修改系统库目录；deps 已加入 .gitignore，不上传二进制包。
下载 SHA256 仅作为来源记录，不声称完成独立的可信校验。

下载失败就停在这里，不继续构建 ort_check。Windows 开代理不一定意味着 WSL 已配置代理；
不要盲目把 Windows 的 127.0.0.1 代理地址照搬到 WSL。提供具体错误后再排查。

新源码是 src/ort_check.cpp：

- Ort::Env：创建 ORT 运行环境，作用域结束自动释放。
- GetVersionString()：查询实际加载的 ORT 动态库版本。
- try/catch：沿用 M0 的异常处理模式。

CMakeLists.txt 新增了一段可选 ORT 查找与链接逻辑：库还没安装时只构建原 video_baseline；
装完后必须重新运行配置命令，才会生成 ort_check 目标。不用 Presets。

本小步成功后，再准备公开 YOLOv8n ONNX 模型并写模型信息检查程序。
成功创建环境不代表模型已经加载或完成推理。

验证记录（2026-12-01）：Agent 已在本机 Ubuntu x86_64 下载并安装此包，
执行配置、构建及 ort_check，实际输出与上面预期一致；原 video_baseline 目标也成功构建。
本人接下来可直接执行配置、编译、运行三句；安装脚本重复执行会识别已有库并跳过下载。

来源：[官方 C++ 安装说明](https://onnxruntime.ai/docs/get-started/with-cpp.html)、
[微软官方 1.22.0 包](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime/1.22.0)。
