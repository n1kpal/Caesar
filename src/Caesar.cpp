#include "Caesar.hpp"
#include "File.hpp"
#include <filesystem>
#include <expected>
#include <string>
#include <windows.h>
#include <iostream>
#include <vector>
#include <span>

using namespace std;

#define BUF_SIZE 4096

void Caesar::crypt_string(int key, span<std::byte> input) {
    if (key < 0) {
        key = 26 - (-key % 26);
    }

    for (size_t i = 0; i < input.size(); i++) {
        char cur_char = static_cast<char>(input[i]);
        if (cur_char >= 65 && cur_char <= 90)
            input[i] = static_cast<std::byte>((cur_char - 65 + key) % 26 + 65);

        else if (cur_char >= 97 && cur_char <= 122)
            input[i] = static_cast<std::byte>((cur_char - 97 + key) % 26 + 97);

        else if (cur_char != 9 && cur_char != 32 && cur_char != 10 && cur_char != 13) {
            cout << "incorrect text in input file";
            exit(0);
        }
    }
}

void Caesar::crypt_file(int key, const std::string &input_path, const std::string &output_path) noexcept {
    expected<File, error_code> temp = File::try_open(filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
    if (!temp) {
        cout << "Couldn't open input file";
        exit(1);
    }
    File input = move(temp.value());
    temp = File::try_open(filesystem::path(output_path), GENERIC_WRITE, CREATE_ALWAYS);
    if (!temp) {
        cout << "Couldn't open output file";
        exit(1);
    }
    File output = move(temp.value());

    vector<std::byte> buf(BUF_SIZE);

    size_t cur = 0;
    while (true) {
        try {
            cur = input.read(buf);
        } catch(...) {
            cout << "Error reading input file";
            exit(1);
        }

        if (cur == 0) {
            cout << "Compleat";
            break;
        }

        try {
            span<std::byte> temp(buf.data(), cur);
            crypt_string(key, temp);
            output.write_all(temp);
        } catch(...) {
            cout << "Error writing output file";
            exit(1);
        }
    }
}

/*
void Caesar::bruteforce(const string &input_path) noexcept {
    for (int i = 0; i < 26; i++) {

    }
}
 */