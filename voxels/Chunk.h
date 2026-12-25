
#ifndef VOXELENGINE_CHUNK_H
#define VOXELENGINE_CHUNK_H

#define CHUNK_W 16
#define CHUNK_H 16
#define CHUNK_D 16
#define CHUNK_VOL (CHUNK_W * CHUNK_H * CHUNK_D)

class Lightmap;
class voxel;


class Chunk {
public:
    int x,y,z;
    voxel* voxels;
    Lightmap* lightmap;
    bool modified = true;
    Chunk(int x,int y,int z);
    ~Chunk();
    


};


#endif //VOXELENGINE_CHUNK_H
