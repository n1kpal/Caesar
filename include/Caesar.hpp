#pragma once
#include <string>
#include <vector>
#include <span>

class Caesar {
  public:
    static void crypt_file(int key, const std::string &input_path, const std::string &output_path) noexcept;
    static void bruteforce(const std::string &input_path) noexcept;
  private:
    static void crypt_string(int key, std::span<std::byte> input);
};