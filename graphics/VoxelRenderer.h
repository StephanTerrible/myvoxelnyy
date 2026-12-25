//
// Created by StepanNew on 06.12.2026.
//

#ifndef VOXELENGINE_VOXELRENDERER_H
#define VOXELENGINE_VOXELRENDERER_H

#include "stdlib.h"

class Mesh;
class Chunk;

class VoxelRenderer {
    float* buffer;
    size_t capacity;
public:
    VoxelRenderer(size_t capacity);
    ~VoxelRenderer();

    Mesh* render(Chunk* chunk,const Chunk** chunks);

};


#endif //VOXELENGINE_VOXELRENDERER_H
