#pragma once
#include <string>

class Caesar {
  public:
    static void crypt_file(int key, const std::string &input_path, const std::string &output_path) noexcept;
    static void bruteforce(const std::string &input_path) noexcept;
    static void crack(const std::string &input_path) noexcept;
};