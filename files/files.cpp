//
// Created by StepanNew on 16.12.2026.
//

#include "files.h"
#include <fstream>
#include <iostream>
using namespace std;

bool write_binary_file(string filename,const char* data,size_t size) {
    ofstream output(filename, ios::binary);
    if (!output.is_open())
        return false;
    output.write(data,size);
    output.close();
    return true;
}
bool read_binary_file(string filename, char* data,size_t size) {
    ifstream output(filename, ios::binary);
    if (!output.is_open())
        return false;
    output.read(data,size);
    output.close();
    return true;
}

