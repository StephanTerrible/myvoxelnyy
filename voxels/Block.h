//
// Created by StepanNew on 26.12.2026.
//

#ifndef VOXELENGINE_BLOCK_H
#define VOXELENGINE_BLOCK_H

class Block {
public:
    static Block* blocks[256];


    const unsigned int id;



    int textureFaces[6];
    unsigned char emission[3];
    unsigned char drawGroup = 0;
    bool lightPassing = false;
    
    Block(unsigned int id,int texture);
};


#endif //VOXELENGINE_BLOCK_H
