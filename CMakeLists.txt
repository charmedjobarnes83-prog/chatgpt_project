cmake_minimum_required(VERSION 3.22)
project(infer_pipeline VERSION 0.1.0 LANGUAGES CXX)

option(ENABLE_SANITIZERS "Enable ASan and UBSan on GCC/Clang" OFF)
find_package(OpenCV 4 REQUIRED COMPONENTS core videoio)

add_executable(video_baseline src/main.cpp)
target_compile_features(video_baseline PRIVATE cxx_std_17)
target_include_directories(video_baseline SYSTEM PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(video_baseline PRIVATE ${OpenCV_LIBS})
if(MSVC)
    target_compile_options(video_baseline PRIVATE /W4)
else()
    target_compile_options(video_baseline PRIVATE -Wall -Wextra -Wpedantic)
endif()

# M1: optional native ONNX Runtime CPU check; M0 can still build without it.
set(ORT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/deps/onnxruntime" CACHE PATH "ONNX Runtime directory")
if(EXISTS "${ORT_ROOT}/include/onnxruntime_cxx_api.h" AND
   EXISTS "${ORT_ROOT}/lib/libonnxruntime.so")
    add_library(onnxruntime SHARED IMPORTED)
    set_target_properties(onnxruntime PROPERTIES
        IMPORTED_LOCATION "${ORT_ROOT}/lib/libonnxruntime.so"
        INTERFACE_INCLUDE_DIRECTORIES "${ORT_ROOT}/include"
    )
    add_executable(ort_check src/ort_check.cpp)
    target_compile_features(ort_check PRIVATE cxx_std_17)
    target_link_libraries(ort_check PRIVATE onnxruntime)
    set_target_properties(ort_check PROPERTIES BUILD_RPATH "${ORT_ROOT}/lib")
    add_executable(model_info src/model_info.cpp)
    target_compile_features(model_info PRIVATE cxx_std_17)
    target_link_libraries(model_info PRIVATE onnxruntime)
    set_target_properties(model_info PROPERTIES BUILD_RPATH "${ORT_ROOT}/lib")
else()
    message(STATUS "ORT not installed: video_baseline only. See docs/M1-01-ORT.md")
endif()
if(ENABLE_SANITIZERS)
    if(MSVC)
        message(FATAL_ERROR "Use GCC/Clang in Ubuntu for this sanitizer preset")
    endif()
    target_compile_options(video_baseline PRIVATE -g -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(video_baseline PRIVATE -fsanitize=address,undefined)
endif()
