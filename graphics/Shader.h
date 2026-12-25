//
// Created by StepanNew on 09.11.2026.
//

#ifndef VOXELENGINE_SHADER_H
#define VOXELENGINE_SHADER_H
#include <string>
#include <glm/glm.hpp>
using namespace std;


class Shader {
public:
    unsigned int id;
    Shader(unsigned int id);
    ~Shader();

    void use();
    void uniformMatrix(string name,glm::mat4 matrix);
};

extern Shader* load_shader(string vertexFile,string fragmentFile);


#endif //VOXELENGINE_SHADER_H
