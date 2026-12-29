//
// Created by StepanNew on 06.12.2026.
//

#include "Chunk.h"
#include "voxel.h"
#include <math.h>
#include <glm/glm.hpp>
#include <glm/gtc/noise.hpp>
#include "../lightning/Lightmap.h"
#include "Chunks.h"
using namespace glm;

Chunk::Chunk(int xpos,int ypos,int zpos) : x(xpos),y(ypos),z(zpos) {
    voxels = new voxel[CHUNK_VOL];
    lightmap = new Lightmap();

        for (int z = 0; z < CHUNK_D; z++) {
            for (int x = 0; x < CHUNK_W; x++) {
                int real_x = x + this->x * CHUNK_W;
                int real_z = z + this->z * CHUNK_D;
                //float height = -perlin(vec3(real_x*0.025f,real_z*0.025f,0.0f));
                //height += perlin(vec3(real_x*0.06125f,real_z*0.006125f,0.0f)) * 0.5f;
                for (int y = 0; y < CHUNK_H; y++) {
                    int real_y = y + this->y * CHUNK_H;
                    int id = glm::perlin(glm::vec3(real_x*0.0125f,real_y*0.0125f,real_z*0.0125f)) > 0.1f;
                    if (id == 1)
                        id = 2;
                    if (real_y <= 2) {
                        id = 5;
                    }
                    if (real_y <= 1) {
                        id = 2;
                    }
                    if (real_y == 0) {
                        id = 3;
                    }

                voxels[(y * CHUNK_D + z) * CHUNK_W + x].id = id;
            }
        }
    }
}

Chunk::~Chunk() {
    delete lightmap;
    delete[] voxels;
}
