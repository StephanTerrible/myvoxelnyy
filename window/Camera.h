//
// Created by StepanNew on 27.11.2026.
//

#ifndef VOXELENGINE_CAMERA_H
#define VOXELENGINE_CAMERA_H

#include <glm/glm.hpp>
using namespace glm;

class Camera {
private:
    void updateVectors();
public:
    vec3 front;
    vec3 up;
    vec3 right;

    vec3 position;
    float fov;
    mat4 rotation;
    Camera(vec3 position,float fov);

    void rotate(float x,float y,float z);

    mat4 getProjection();
    mat4 getView();
};


#endif //VOXELENGINE_CAMERA_H
