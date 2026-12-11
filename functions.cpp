#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <vector>
using namespace std;

vector<string> getAscii(string filePath) {
    vector<string> asciiText;
    string line;
    ifstream ascii;
    ascii.open(filePath);

    if (ascii.is_open()) {
        while (getline(ascii, line)) {
            asciiText.push_back(line);
        }
        ascii.close();
    } else {
        asciiText.push_back("couldn't find file");
    }

    return asciiText;
}