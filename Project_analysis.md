## run
const double fps = capture.get(cv::CAP_PROP_FPS);<br>
CAP_PROP_FPS : 获取“帧率”属性时使用的标识
```cpp
capture.get(cv::CAP_PROP_FPS);          // 查询帧率
capture.get(cv::CAP_PROP_FRAME_WIDTH); // 查询画面宽度
capture.get(cv::CAP_PROP_FRAME_HEIGHT);// 查询画面高度
```
RAII的好处
```cpp
cv::VideoWriter writer; 
cv::VideoCapture capture(filename);
/*writer和capture都是定义在run()内部，均为局部对象
正常退出或异常离开函数时，已构造好的对象会自动析构释放资源
*/
```
完整路径
```
检查输入输出路径
    ↓
打开输入视频，检查是否成功
    ↓
获取并检查原视频 FPS
    ↓
确保输出目录存在
    ↓
准备变量，开始总计时
    ↓
循环：
    读取并解码下一帧，累计读取耗时
    → 失败或图片为空：退出循环
    → 首次有效帧：打开输出视频
    → 写出当前帧，累计写调用耗时(写在新视频中)
    → count 加一
    ↓
关闭输出视频，完成编码收尾
    ↓
计算总处理耗时，检查是否处理过有效帧
    ↓
打印统计，返回成功

```
## CMakeLists
`cmake -S . -B build/simple`

`cmake --build build/simple`

`./build/simple/video_baseline assets/test.mp4 out/simple.avi`


