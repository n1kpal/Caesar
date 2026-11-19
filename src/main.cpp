#include "Caesar.hpp"
#include <iostream>
#include <string>


using namespace std;

int main(int argc, char* argv[]) {
    string mode(argv[1]);

    if (mode == "decrypt" || mode == "encrypt") {
        int key = stoi(argv[2]);
        string input(argv[3]);
        string output(argv[4]);
        
        if (mode == "encrypt") {
            key = -key;
        }

        Caesar::crypt_file(key, input, output);
    }
}
