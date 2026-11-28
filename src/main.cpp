#include "Caesar.hpp"
#include <iostream>
#include <string>

#define err_args() \
    cout << "Incorrect write args"; \
    exit(1)

using namespace std;

int main(int argc, char* argv[]) {
    ios_base::sync_with_stdio(false);

    string mode(argv[1]);

    if (mode == "decrypt" || mode == "encrypt") {
        if (argc != 5) {
            err_args(); 
        }

        {
            int i = 0;
            while (argv[2][i] != 0) {
                if (!(48 <= argv[2][i] && argv[2][i] <= 57)) {
                    err_args();
                }
                i++;
            }
        }

        int key = stoi(argv[2]);
        
        if (mode == "decrypt") {
            key = -key;
        }

        Caesar::crypt_file(key, argv[3], argv[4]);
    }
    else if (mode == "bruteforce") {
        if (argc != 3) {
            err_args();
        }

        Caesar::bruteforce(argv[2]);
    } else if (mode == "crack") {
        if (argc != 3) {
            err_args();
        }

        Caesar::crack(argv[2]);
    }
}
