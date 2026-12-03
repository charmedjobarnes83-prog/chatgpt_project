# M1-04：将图片整理为模型输入数据

沿用 image_prepare，在缩放填充后调用 include/preprocess.hpp 的 toRgbNchw。
本步只转换数据，不加载模型、不执行 Run、不产生检测框。

```bash
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/image_prepare assets/test.jpg out/tensor-preview.png
```

新增输出应包含：

```text
tensor_shape=[1,3,480,640]
tensor_type=float32
tensor_order=RGB NCHW
tensor_elements=921600
```

tensor_range 应在0到1内，不要求正好出现0和1。
921600 = 1×3×480×640，是float元素个数，不是图片数量。
tensor-preview.png仍是填充后的BGR图片预览；RGB/NCHW数组仅保存在运行时的inputData中，没有编码保存，也还没创建Ort::Value。

## 三个功能块

1. cvtColor：BGR转RGB，仅交换颜色通道顺序。
2. convertTo：uint8转float32，并乘1/255，把0–255映射到0–1。
3. 双层循环：逐像素读取，将RGB交错排列变为先全部R、再全部G、再全部B。只有一张图片，所以形状为[1,3,H,W]。

源像素(蓝10,绿20,红30)会变成R=30/255、G=20/255、B=10/255。
转换函数不改变传入的BGR原图，因此预览保存仍用原来的prepared。

测试入口：`ctest --test-dir build/simple --output-on-failure`。
已知2×2图校验RGB顺序、除255、跨通道/行偏移、非连续ROI以及无效输入，不依赖肉眼检查。

注意：此前本人把填充值改成BGR(100,124,114)，本轮保留学习修改。正式推理及参考结果对照前，应统一为约定的(114,114,114)；否则与标准预处理不一致。本步通过不代表检测正确性通过。

下一步：将inputData包装为ORT输入张量，再调用Session::Run。
