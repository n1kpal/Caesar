#include "Caesar.hpp"
#include "File.hpp"
#include <filesystem>
#include <expected>
#include <string>
#include <windows.h>
#include <iostream>
#include <vector>

#define BUF_SIZE 4096

void Caesar::crypt(int key, std::string input_path, std::string output_path) noexcept {
    std::expected<File, std::error_code> temp = File::try_open(std::filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
    if (!temp) {
        std::cout << "Couldn't open input file";
        exit(1);
    }
    File input = std::move(temp.value());
    temp = File::try_open(std::filesystem::path(output_path), GENERIC_WRITE, CREATE_ALWAYS);
    if (!temp) {
        std::cout << "Couldn't open output file";
        exit(1);
    }
    File output = std::move(temp.value());

    std::vector<std::byte> buf(BUF_SIZE);
    std::size_t cur = 0;
    while (true) {
        try {
            cur = input.read(buf);
        } catch(...) {
            std::cout << "Error reading input file";
            exit(1);
        }

        if (cur == 0) {
            std::cout << "compleat";
            break;
        }

        if (key < 0) {
            key = 26 - (-key % 26);
        }
        std::vector<std::byte> temp(cur);
        for (int i = 0; i < cur; i++) {
            char cur_char = static_cast<char>(buf[i]);
            if (cur_char >= 65 && cur_char <= 90)
                temp[i] = static_cast<std::byte>((cur_char - 65 + key) % 26 + 65);

            else if (cur_char >= 97 && cur_char <= 122)
                temp[i] = static_cast<std::byte>((cur_char - 97 + key) % 26 + 97);

            else if (cur_char != 9 && cur_char != 32 && cur_char != 10 && cur_char != 13) {
                std::cout << "incorrect text in input file";
                exit(0);
            }
            else 
                temp[i] = buf[i];
        }

        try {
            output.write_all(temp);
        } catch(...) {
            std::cout << "Error writing output file";
            exit(1);
        }
    }
}