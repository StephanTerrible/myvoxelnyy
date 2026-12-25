//
// Created by StepanNew on 16.12.2026.
//

#ifndef VOXELENGINE_LIGHTSOLVER_H
#define VOXELENGINE_LIGHTSOLVER_H

#include <queue>
using namespace std;

class Chunks;


struct lightentry {
    int x;
    int y;
    int z;
    unsigned char light;
};


class LightSolver {
    queue<lightentry> addqueue;
    queue<lightentry> remqueue;
    Chunks* chunks;
    int channel;
public:
    LightSolver(Chunks* chunks,int channel);
    void add(int x,int y,int z);
    void add(int x,int y,int z,int emission);
    void remove(int x,int y,int z);
    void solve();
};


#endif //VOXELENGINE_LIGHTSOLVER_H
