#pragma once
#include <string>

class Caesar {
  public:
    static void crypt(int key, std::string input, std::string output) noexcept;
};