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

int asciiSize(vector<string> file, Font consola, float fontSize) {
    int max = 0;
    for (string line : file) {
        int c = MeasureTextEx(consola, line.c_str(), fontSize, 0.0f).x;
        if (c > max){
            max = c;
        }
    }
    return max;
}