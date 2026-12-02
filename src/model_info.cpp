// M1-02: load an ONNX model and inspect its interface. No inference yet.
#include <onnxruntime_cxx_api.h>
#include <exception>
#include <filesystem>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: model_info MODEL.onnx\n";
        return 2;
    }
    try {
        if (!std::filesystem::is_regular_file(argv[1])) {
            throw std::runtime_error("Model file does not exist");
        }
        Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "model_info");
        Ort::SessionOptions options;
        options.SetIntraOpNumThreads(1);
        // The environment and options must exist before creating the session.
        Ort::Session session(env, argv[1], options);
        Ort::AllocatorWithDefaultOptions allocator;

        std::cout << "Model loaded successfully\n";
        std::cout << "input_count=" << session.GetInputCount() << '\n';
        for (std::size_t i = 0; i < session.GetInputCount(); ++i) {
            auto name = session.GetInputNameAllocated(i, allocator);
            auto type = session.GetInputTypeInfo(i);
            auto tensor = type.GetTensorTypeAndShapeInfo();
            std::cout << "input[" << i << "] name=" << name.get()
                      << " type=" << (tensor.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT
                                          ? "float32" : "other")
                      << " shape=[";
            const auto shape = tensor.GetShape();
            for (std::size_t j = 0; j < shape.size(); ++j) {
                if (j != 0) std::cout << ", ";
                std::cout << shape[j];
            }
            std::cout << "]\n";
        }

        std::cout << "output_count=" << session.GetOutputCount() << '\n';
        for (std::size_t i = 0; i < session.GetOutputCount(); ++i) {
            auto name = session.GetOutputNameAllocated(i, allocator);
            auto type = session.GetOutputTypeInfo(i);
            auto tensor = type.GetTensorTypeAndShapeInfo();
            std::cout << "output[" << i << "] name=" << name.get()
                      << " type=" << (tensor.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT
                                          ? "float32" : "other")
                      << " shape=[";
            const auto shape = tensor.GetShape();
            for (std::size_t j = 0; j < shape.size(); ++j) {
                if (j != 0) std::cout << ", ";
                std::cout << shape[j];
            }
            std::cout << "]\n";
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Model error: " << error.what() << '\n';
        return 1;
    }
}

/*
cmake -S . -B build/simple
cmake --build build/simple
./build/simple/model_info models/yolov8n.onnx
*/