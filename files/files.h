
#ifndef VOXELENGINE_FILES_H
#define VOXELENGINE_FILES_H
#include <string>

using namespace std;

extern bool write_binary_file(string filename,const char* data,size_t size);
extern bool read_binary_file(string filename, char* data,size_t size);

#endif //VOXELENGINE_FILES_H
