#include <bits/stdc++.h>

using namespace std;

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

int main() {
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < 26; j++) {
            cout << tab_low[i][j] << ' ' << tab_hig[i][j] << "    ";
        }
        cout << endl;
    }
}