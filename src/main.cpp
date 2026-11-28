#include "Caesar.hpp"
#include <iostream>
#include <string>

#define err_args() \
    cout << "Incorrect write args"; \
    exit(1)

using namespace std;

int main(int argc, char* argv[]) {
    ios_base::sync_with_stdio(false);

    if (argc < 2) {
        cout << "mode not specified, you can use:" << endl;
        cout << ".\\bin\\main.exe encrypt [key] [input_path] [output_path]" << endl;
        cout << ".\\bin\\main.exe decrypt [key] [input_path] [output_path]" << endl;
        cout << ".\\bin\\main.exe bruteforce [input_path]" << endl;
        cout << ".\\bin\\main.exe crack [input_path]" << endl;
        exit(0);
    }

    string mode(argv[1]);

    if (mode == "decrypt" || mode == "encrypt") {
        if (argc != 5) {
            cout << "incorrect quantity arguments, was expected:" << endl;
            cout << ".\\bin\\main.exe" << mode << " [key] [input_path] [output_path]";
            exit(0);
        }

        int key = 0;
        try {
            key = stoi(argv[2]);
        } catch(...) {
            cout << "incorrect key" << argv[2] << endl;
            cout << "was expected number";
            exit(0);
        }
        
        if (mode == "decrypt") {
            key = -key;
        }

        Caesar::crypt_file(key, argv[3], argv[4]);
    }
    else if (mode == "bruteforce") {
        if (argc != 3) {
            cout << "incorrect quantity arguments, was expected:" << endl;
            cout << ".\\bin\\main.exe brutforce [input_path]";
            exit(0);
        }

        Caesar::bruteforce(argv[2]);
    } else if (mode == "crack") {
        if (argc != 3) {
            cout << "incorrect quantity arguments, was expected:" << endl;
            cout << ".\\bin\\main.exe crack [input_path]";
            exit(0);
        }

        Caesar::crack(argv[2]);
    } else {
        cout << "unknown mode " << argv[1] << " you can use:" << endl;
        cout << ".\\bin\\main.exe encrypt [key] [input_path] [output_path]" << endl;
        cout << ".\\bin\\main.exe decrypt [key] [input_path] [output_path]" << endl;
        cout << ".\\bin\\main.exe bruteforce [input_path]" << endl;
        cout << ".\\bin\\main.exe crack [input_path]" << endl;
    }
}
