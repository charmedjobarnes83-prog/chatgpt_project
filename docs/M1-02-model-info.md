# M1-02：加载公开模型，查看输入输出

ORT（ONNX Runtime）是模型推理引擎；ONNX 是模型格式；YOLOv8n 是目标检测模型。
本步仅加载并检查模型接口，不读图片、不调用 Run、不做检测或测速。

在 Ubuntu 的 infer-pipeline 目录执行：

```bash
python3 scripts/download_model.py
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/model_info models/yolov8n.onnx
```

预期：

```text
Model loaded successfully
input_count=1
input[0] name=images type=float32 shape=[1, 3, 480, 640]
output_count=1
output[0] name=output0 type=float32 shape=[1, 84, 6300]
```

输入按 NCHW 解读：1 张图片、3 通道、高 480、宽 640。这不是素材原始尺寸，后续要做缩放和填充。
输出 6300 个候选位置，每个有 4 个框参数与 80 类分数；尚未经过本项目的阈值筛选和 NMS，不能说检测到 6300 个物体。

先理解创建环境 → 设置会话选项 → 创建 Session 加载模型 → 查询输入输出。
两个 for 循环只是逐项打印名字、数据类型和维度。保持 name/type 对象活着，再访问其所拥有的信息。

## 模型来源与契约

- 发布者：[莱昂大学机器人组的公开导出仓库](https://huggingface.co/unileon-robotics/YOLO8-ONNX)。
- 这是该发布者从 Ultralytics YOLOv8 权重导出的模型，不称为 Ultralytics 官方发布的 ONNX 文件。
- 文件：yolov8n.onnx；固定修订前缀：1aea695；SHA256：fa2c856b0effedce4f49fffd121f438247a64c8f633bf0e6d5e5960e869ccc5a。
- 发布者说明：FP32、静态 480×640、opset 12、80 类，类别名在模型 metadata 的 names 字段。
- 发布者标注 AGPL-3.0；权重留在已忽略的 models/，不提交到项目 Git。
- 输入输出以本机 ORT 实际查询为准；对照检测正确性将在后续完成，当前只验证可加载和接口。
- 原规划的 640×640 改为这份已发布模型的高480/宽640，避免为了本步额外安装大型训练/导出依赖。

下一步才是单张图片预处理及 Run 推理。

验证记录（2026-12-01）：Agent 已运行下载脚本并通过指定 SHA256，Ubuntu 中配置/编译成功，实际输出与上述预期一致。本人运行和理解情况待确认。
