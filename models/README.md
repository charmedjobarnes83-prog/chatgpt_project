# 模型（M1 再准备）

当前 M0 不加载模型。后续默认使用通用预训练 YOLOv8n 的 ONNX 检测模型，先用 CPU。
旧的自训练模型不作为前置条件，也不要把 RKNN 专用导出模型当作通用 ONNX 示例直接替换。

当前已采用公开导出模型：batch=1、静态高480/宽640、FP32、opset12，输出 [1,84,6300]，后续自行 NMS；
记录导出工具版本、完整导出命令、opset、输入输出名称/形状、类别表、模型 SHA256 和来源许可。
实际形状必须通过 ORT 元数据验证，不凭文件名推断；不支持的布局明确报错。

导出参数以 [Ultralytics 官方文档](https://docs.ultralytics.com/modes/export/) 为准。
下载脚本：`python3 scripts/download_model.py`。已由 Agent 下载校验并用 ORT C++ 加载成功；检测数值正确性尚未验证。
发布者、固定修订、SHA256 与许可见 [M1-02 说明](../docs/M1-02-model-info.md)。这是公开第三方导出，不称为官方 ONNX 文件。
