### 一个简单案例
`mkdir demo`

`cd demo`

`touch main.cpp`
```cpp
#include <iostream>
int main()
{
    std::cout << "Hello CMake!" << std::endl;
    return 0;
}
```
手动编译 `g++ main.cpp -o hello`
```
编译main.cpp生成一个可执行文件hello
后续直接./hello即可
```
cmake编译
```cpp
cmake_minimum_required(VERSION 3.16)
#要求 CMake 至少为 3.16
project(CMakeDemo LANGUAGES CXX)
#项目名为 CMakeDemo，使用 C++
add_executable(hello main.cpp)
#用 main.cpp 构建名为 hello 的可执行目标
```
`cmake -S . -B build` :检查编译环境、读取项目配置并生成构建文件，还没有编译程序
```
-S .     ：源码目录是当前目录，CMake 到这里读取 CMakeLists.txt
-B build ：把生成的构建文件放到 build 目录
```
`cmake --build build` :调用编译工具，完成编译和链接

`./build/hello`  : 运行

### 编译多个源文件
```
cmake-demo/
├── CMakeLists.txt
├── main.cpp
├── include/
│   └── add.h
└── src/
    └── add.cpp
```
cmake
```cpp
cmake_minimum_required(VERSION 3.16)

project(CMakeDemo LANGUAGES CXX)

add_executable(hello
    main.cpp
    src/add.cpp
)
//类似于 g++ main.cpp src/add.cpp -o hello

target_include_directories(hello PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
//告诉编译器去哪找头文件
//CMAKE_CURRENT_SOURCE_DIR表示当前正在处理的CMakeLists.txt所在的源码目录 
//${..}是读取变量的写法

set_target_properties(hello PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_options(hello PRIVATE -Wall)
```
继续执行

`cmake -S . -B build`

`cmake --build build`

`./build/hello`

### 把一个模块编译成静态库
cmake
```cpp
cmake_minimum_required(VERSION 3.16)

project(CMakeDemo LANGUAGES CXX)

# 构建一个静态库目标
add_library(math_utils STATIC
    src/add.cpp
)//关键之处，生成静态库 生成的产物一般叫作libmath_utils.a

# 库自己编译时需要这些头文件，
# 使用这个库的目标也需要这些头文件
target_include_directories(math_utils PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 构建可执行程序
add_executable(hello
    main.cpp
)

# hello 使用 math_utils
target_link_libraries(hello PRIVATE
    math_utils
)//hello 依赖并链接 math_utils
```