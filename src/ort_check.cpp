// M1 first step: check the native library, without loading a model.
#include <onnxruntime_cxx_api.h>
#include <exception>
#include <iostream>

int main() {
    try {
        //创建ORT运行环境
        Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "ort_check");
        
        //查询并打印版本
        const OrtApiBase* apiBase = OrtGetApiBase();
        const char* version = apiBase->GetVersionString();
        std::cout << "ONNX Runtime version: " << version << '\n';

        std::cout << "ORT environment created successfully\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "ORT error: " << error.what() << '\n';
        return 1;
    }
}
 