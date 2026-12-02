# M1-03：单图缩放与填充

输入一张普通图片，按比例缩放，再用灰色填充到当前模型要求的宽640、高480；保存预览 PNG。
这个步骤叫 letterbox，不将原图直接拉伸变形。当前只处理尺寸，不加载模型、不识别物体。

自己准备图片放到 assets/test.jpg。直接用 JPEG 或 PNG 均可，传入真实文件名，不是将视频改后缀。

```bash
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/image_prepare assets/test.jpg out/prepared.png
```

打开 out/prepared.png：应是640×480，原画面基本保持比例，空余区域填灰色；原图比例相同则没有填充。
输出不覆盖已有文件，再次运行换名。输入、输出路径相对于当前项目目录。

学习顺序按功能块：读图 → 计算缩放比例和尺寸 → resize → 计算四周填充 → copyMakeBorder → 保存并打印。
先理解为什么保持比例，不要求记住所有 OpenCV 参数。

此阶段只构造 BGR uint8 预览，不可直接当作完整模型输入；下一小步还要 BGR→RGB、除以255转float32、HWC→NCHW，然后才构造 ORT 输入张量和 Run。
本例按当前固定模型尺寸编写；后续抽取预处理函数时由实际模型信息传入尺寸，并保留缩放/填充值用于检测框还原。
整像素缩放有舍入误差；当前使用std::round，正式数值对照要与参考预处理统一舍入规则。不得将本预览通过当作完整预处理数值验收。

2026-12-02 Agent 验证：Ubuntu 构建通过；生成720×1280竖图、1280×720横图、640×480等比例图，输出PNG尺寸均为640×480，预期填充分别为左右185、上下60、无填充；拒绝覆盖、缺参数和缺失图片路径验证通过。本人素材运行和学习待确认。

接口说明：[OpenCV resize](https://docs.opencv.org/4.x/da/d54/group__imgproc__transform.html)、
[OpenCV 图像读写](https://docs.opencv.org/4.x/d4/da8/group__imgcodecs.html)。
