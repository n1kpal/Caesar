#include "Caesar.hpp"
#include "File.hpp"
#include <filesystem>
#include <expected>
#include <string>
#include <windows.h>
#include <iostream>
#include <array>
#include <span>

using namespace std;

#define BUF_SIZE 4096

#define crypt_char(chr, key, out) \
    if ('a' <= chr && chr <= 'z') { \
        out = static_cast<std::byte>(tab_low[chr - 'a'][key]); \
    } else if ('A' <= chr && chr <= 'Z') { \
        out = static_cast<std::byte>(tab_hig[chr - 'A'][key]); \
    } else { \
        out = static_cast<std::byte>(chr); \
    }

constexpr array<array<char, 26>, 26> tab_low = []() constexpr {
    array<array<char, 26>, 26> res{};
    for (int key = 0; key < 26; key++) {
        for (int chr = 0; chr < 26; chr++) {
            res[chr][key] = (chr + key) % 26 + 'a';
        }
    }
    return res;
}();

constexpr array<array<char, 26>, 26> tab_hig = []() constexpr {
    array<array<char, 26>, 26> res{};
    for (int key = 0; key < 26; key++) {
        for (int chr = 0; chr < 26; chr++) {
            res[chr][key] = (chr + key) % 26 + 'A';
        }
    }
    return res;
}();

constexpr std::array<double, 26> freq = {
    8.2,   1.5,   2.8,   4.3,   12.7,  2.2,   2.0,
    6.1,   7.0,   0.15,  0.77,  4.0,   2.4,   6.7,
    7.5,   1.9,   0.095, 6.0,   6.3,   9.1,   2.8,
    0.98,  2.4,   0.15,  2.0,   0.074
};


void Caesar::crypt_file(int key, const std::string &input_path, const std::string &output_path) noexcept {
    expected<File, error_code> temp = File::try_open(filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
    if (!temp) {
        cout << "Couldn't open input file";
        exit(0);
    }
    File input = move(temp.value());
    temp = File::try_open(filesystem::path(output_path), GENERIC_WRITE, CREATE_ALWAYS);
    if (!temp) {
        cout << "Couldn't open output file";
        exit(0);
    }
    File output = move(temp.value());

    array<std::byte, BUF_SIZE> buf;

    if (key < 0) {
        key = 26 - (-key % 26);
    }

    int cur = 0;
    while (true) {
        try {
            cur = input.read(buf);
        } catch(...) {
            cout << "Error reading input file";
            exit(0);
        }

        if (cur == 0) {
            cout << "Complete";
            break;
        }

        span<std::byte> temp(buf.data(), cur);
        for (int i = 0; i < temp.size(); i++) {
            crypt_char(static_cast<char>(temp[i]), key, temp[i]);
        }

        try {
            output.write_all(temp);
        } catch(...) {
            cout << "Error writing output file";
            exit(0);
        }
    }
}

void Caesar::bruteforce(const string &input_path) noexcept {
    for (int key = 0; key < 26; key++) {
        cout << "key " << key << ":\n";
        expected<File, error_code> temp = File::try_open(filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
        if (!temp) {
            cout << "Couldn't open input file";
            exit(0);
        }
        File input = move(temp.value());

        array<std::byte, BUF_SIZE> buf;

        int cur = 0;
        while (true) {
            try {
                cur = input.read(buf);
            } catch(...) {
                cout << "Error reading input file";
                exit(0);
            }

            if (cur == 0) {
                cout << endl << endl;
                break;
            }

            for (int i = 0; i < cur; i++) {
                crypt_char(static_cast<char>(buf[i]), (26 - key) % 26, buf[i]);
                cout << static_cast<char>(buf[i]);
            }
        }
    }
}

void Caesar::crack(const std::string &input_path) noexcept {
    expected<File, error_code> temp = File::try_open(filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
    if (!temp) {
        cout << "Couldn't open input file";
        exit(0);
    }
    File input = move(temp.value());

    array<std::byte, BUF_SIZE> buf;

    array<double, 26> cur_freq{};
    int cur = 0;
    size_t cnt = 0;
    while (true) {
        try {
            cur = input.read(buf);
        } catch(...) {
            cout << "Error reading input file";
            exit(0);
        }

        if (cur == 0) break;

        char cur_char;
        for (int i = 0; i < cur; i++) {
            cur_char = tolower(static_cast<char>(buf[i]));
            if ('a' <= cur_char && cur_char <= 'z') {
                cur_freq[cur_char - 'a']++;
                cnt++;
            }
        }
    }

    if (cnt == 0) {
        cout << "input file not contains letters";
        exit(0);
    }

    for (int i = 0; i < 26; i++) cur_freq[i] = cur_freq[i] * 100 / cnt;

    int res_key = 0;
    double min_dif = 0xffffffff;
    for (int key = 0; key < 26; key++) {
        double cur_dif = 0;
        for (int i = 0; i < 26; i++) {
            cur_dif += abs(cur_freq[(i + key) % 26] - freq[i]) * abs(cur_freq[(i + key) % 26] - freq[i]);
        }
        if (cur_dif < min_dif) {
            min_dif = cur_dif;
            res_key = key;
        }
    }


    cout << "found key: " << res_key << endl;


    try {
        input.close();
        input = File::open(filesystem::path(input_path), GENERIC_READ, OPEN_EXISTING);
    } catch(...) {
        cout << "Couldn't open input file";
        exit(0);
    }

    while (true) {
        try {
            cur = input.read(buf);
        } catch(...) {
            cout << "Error reading input file";
            exit(0);
        }

        if (cur == 0) break;

        for (int i = 0; i < cur; i++) {
            crypt_char(static_cast<char>(buf[i]), (26 - res_key) % 26, buf[i]);
            cout << static_cast<char>(buf[i]);
        }
    }
}
