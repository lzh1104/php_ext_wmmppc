#include <string>
#include <cstring>
#include "security.h" // 包含 Octets 和 ARCFourSecurity 的定义


extern "C" {

#include "php.h"

int wm_rc4_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
) {
    if (!key || !data || !output_buffer || !output_len) {
        return -1;
    }

    try {
        std::string key_str(key, key_len);
        std::string data_str(data, data_len);
        std::string result = wm_rc4(key_str, data_str);

        // 分配输出内存（使用 malloc，以便 PHP 的 zend_string 或 free 能处理）
        *output_len = result.size();
        *output_buffer = (char*)malloc(*output_len);
        if (!*output_buffer) {
            return -1;
        }
        memcpy(*output_buffer, result.data(), *output_len);
        return 0; // success
    } catch (...) {
        // 捕获所有 C++ 异常，防止崩溃
        return -1;
    }
}


// C 接口：输入两个二进制 buffer + 长度，输出结果通过 output_buffer 返回
// 返回值为输出长度，-1 表示错误
// 调用者需 free(*output_buffer)
int wm_compress_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
) {
    if (!key || !data || !output_buffer || !output_len) {
        return -1;
    }

    try {
        std::string key_str(key, key_len);
        std::string data_str(data, data_len);
        std::string result = wm_compress(key_str, data_str);

        // 分配输出内存（使用 malloc，以便 PHP 的 zend_string 或 free 能处理）
        *output_len = result.size();
        *output_buffer = (char*)malloc(*output_len);
        if (!*output_buffer) {
            return -1;
        }
        memcpy(*output_buffer, result.data(), *output_len);
        return 0; // success
    } catch (...) {
        // 捕获所有 C++ 异常，防止崩溃
        return -1;
    }
}


int wm_decompress_c(
    const char* key,      size_t key_len,
    const char* data,     size_t data_len,
    char** output_buffer, size_t* output_len
) {
    if (!key || !data || !output_buffer || !output_len) {
        return -1;
    }

    try {
        std::string key_str(key, key_len);
        std::string data_str(data, data_len);
        std::string result = wm_decompress(key_str, data_str);

        // 分配输出内存（使用 malloc，以便 PHP 的 zend_string 或 free 能处理）
        *output_len = result.size();
        *output_buffer = (char*)malloc(*output_len);
        if (!*output_buffer) {
            return -1;
        }
        memcpy(*output_buffer, result.data(), *output_len);
        return 0; // success
    } catch (...) {
        // 捕获所有 C++ 异常，防止崩溃
        return -1;
    }
}

}