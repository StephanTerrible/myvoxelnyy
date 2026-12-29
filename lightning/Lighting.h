
#ifndef VOXELENGINE_LIGHTING_H
#define VOXELENGINE_LIGHTING_H

class Chunks;
class LightSolver;

class Lighting {
    static Chunks* chunks;
    static LightSolver* solverR;
    static LightSolver* solverG;
    static LightSolver* solverB;
    static LightSolver* solverS;
public:
    static int initialize(Chunks* chunks);
    static void finalize();



    static void clear();
    static void onWorldLoaded();
    static void onBlockset(int x,int y,int z,int id);
};


#endif //VOXELENGINE_LIGHTING_H
