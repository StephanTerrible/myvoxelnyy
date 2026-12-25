//
// Created by StepanNew on 24.11.2026.
//

#ifndef VOXELENGINE_TEXTURE_H
#define VOXELENGINE_TEXTURE_H
#include <string>
using namespace std;

class Texture {
public:
    unsigned int id;
    int width;
    int height;
    Texture(unsigned int id,int width,int height);
    ~Texture();

    void bind();
};

extern Texture* load_texture(string filename);


#endif //VOXELENGINE_TEXTURE_H
