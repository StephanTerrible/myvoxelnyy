

#include "Shader.h"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>

#include "glm/gtc/type_ptr.hpp"
#include <GL/glew.h>
#include <GLFW/glfw3.h>


Shader::Shader(unsigned int id) : id(id) {

}

Shader::~Shader() {
    glDeleteProgram(id);
}

void Shader::use() {
    glUseProgram(id);
}

void Shader::uniformMatrix(string name,glm::mat4 matrix) {
    GLuint transformLoc = glGetUniformLocation(id,name.c_str());
    glUniformMatrix4fv(transformLoc,1,GL_FALSE,glm::value_ptr(matrix));
}



Shader* load_shader(string vertexFile,string fragmentFile) {
    string vertexCode;
    string fragmentCode;
    ifstream vShaderFile;
    ifstream fShaderFile;

    vShaderFile.exceptions(ifstream::failbit | ifstream::badbit);
    fShaderFile.exceptions(ifstream::failbit | ifstream::badbit);
    try {
        vShaderFile.open(vertexFile);
        fShaderFile.open(fragmentFile);
        stringstream vShaderStream,fShaderStream;

        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();

        vShaderFile.close();
        fShaderFile.close();

        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch (ifstream::failure& e) {
        cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" << endl;
        return nullptr;
    }

    const GLchar* vShaderCode = vertexCode.c_str();
    const GLchar* fShaderCode = fragmentCode.c_str();

    GLuint vertex,fragment;
    GLint success;
    GLchar infoLog[512];

    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex,1,&vShaderCode,nullptr);
    glCompileShader(vertex);
    glGetShaderiv(vertex,GL_COMPILE_STATUS,&success);
    if (!success) {
        glGetShaderInfoLog(vertex,512,nullptr,infoLog);
        cerr << "SHADER::VERTEX: compilation failed" << endl;
        cerr << infoLog << endl;
        return nullptr;
    }

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment,1,&fShaderCode,nullptr);
    glCompileShader(fragment);
    glGetShaderiv(fragment,GL_COMPILE_STATUS,&success);
    if (!success) {
        glGetShaderInfoLog(fragment,512,nullptr,infoLog);
        cerr << "SHADER::FRAGMENT: compilation failed" << endl;
        cerr << infoLog << endl;
        return nullptr;
    }
    GLuint id = glCreateProgram();
    glAttachShader(id,vertex);
    glAttachShader(id,fragment);
    glLinkProgram(id);

    glGetProgramiv(id,GL_LINK_STATUS,&success);
    if (!success) {
        glGetProgramInfoLog(id,512,nullptr,infoLog);
        cerr << "SHADER::PROGRAM: linking failed" << endl;
        cerr << infoLog << endl;


        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return nullptr;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return new Shader(id);
}
