#include <iostream>


//open gl
#include <GL/glew.h>
#include <GLFW/glfw3.h>


//openglmath
#include <glm/glm.hpp>
#include <glm/ext.hpp>
using namespace glm;

//headers
#include "graphics/Shader.h"
#include "window/Window.h"
#include "window/Events.h"
#include "graphics/Mesh.h"
#include "graphics/VoxelRenderer.h"
#include "window/Camera.h"
#include "loaders/png_loading.h"
#include "graphics/Texture.h"
#include "voxels/voxel.h"
#include "voxels/Chunk.h"
#include "voxels/Chunks.h"
#include "graphics/LineBatch.h"
#include "files/files.h"
#include "lightning/LightSolver.h"
#include "lightning/Lightmap.h"
#include "lightning/Lighting.h"
#include "voxels/Block.h"

using namespace std;



int WIDTH = 1920;
int HEIGHT = 1080;


float vertices[] = {
    -0.01f,-0.01f,
    0.01f,0.01f,

    -0.01f,0.01f,
    0.01f,-0.01f
};

int attrs[] = {
    2, 0
};


int main() {
    Window::initialize(WIDTH,HEIGHT,"MineKAMPF");
    Events::initialize();


    //текстуры и шейдеры
    Shader* shader = load_shader("res/main.glslv","res/main.glslf");
    if (shader == nullptr) {
        cerr << "failed to load shader" << endl;
        Window::terminate();
        return 1;
    }
    Shader* crosshairShader = load_shader("res/crosshair.glslv","res/crosshair.glslf");
    if (crosshairShader == nullptr) {
        cerr << "failed to load crosshair shader" << endl;
        Window::terminate();
        return 1;
    }
    Shader* linesShader= load_shader("res/lines.glslv","res/lines.glslf");
    if (linesShader == nullptr) {
        cerr << "failed to load lines shader" << endl;
        Window::terminate();
        return 1;
    }


    Texture* texture = load_texture("res/block.png");
    if (texture == nullptr) {
        cerr << "failed to load texture" << endl;
        delete shader;
        Window::terminate();
        return 1;
    }

    {

        // воздух
        Block* block = new Block(0,0);
        block->drawGroup = 1;
        block->lightPassing = true;
        Block::blocks[block->id] = block;

        // зелёный Дёрн
       block = new Block(1,1);
        Block::blocks[block->id] = block;


        //Камень
        block = new Block(2 ,2);
        Block::blocks[block->id] = block;

        //лампа
        block = new Block(4,4);
        block->emission[0] = 10;
        block->emission[1] = 10;
        block->emission[2] = 10;
        Block::blocks[block->id] = block;


        //бедрок
        block = new Block(3,3);
        Block::blocks[block->id] = block;


        //доски
        block = new Block(6,6);
        Block::blocks[block->id] = block;

        //дёрн земля
        block = new Block(5,5);
        block->textureFaces[2] = 5;
        block->textureFaces[3] = 1;
        Block::blocks[block->id] = block;

        //стекло
        block = new Block(7,7);
        block->drawGroup = 2;
        block->lightPassing = true;
        Block::blocks[block->id] = block;


    }

    Chunks* chunks = new Chunks(16,2,16);
    Mesh** meshes = new Mesh*[chunks->volume];
    for (size_t i = 0;i < chunks->volume;i++)
        meshes[i] = nullptr;
    VoxelRenderer renderer(1024*1024*8);
    LineBatch* lineBatch = new LineBatch(4096);

    Lighting::initialize(chunks);


    glClearColor(0.6f, 0.62f, 0.65f,1);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);


    Mesh* crosshair = new Mesh(vertices,4,attrs);
    Camera* camera = new Camera(vec3(96,16,96),radians(90.0f));

    float lastTime = glfwGetTime();
    float delta = 0.0f;

    float camX = 0.0f;
    float camY = 0.0f;

    float speed = 15;


    int choosenBlock = 1;

    Lighting::clear();
    Lighting::onWorldLoaded();


    while (!Window::isShouldClose()) {
        float currentTime = glfwGetTime();
        delta = currentTime - lastTime;
        lastTime = currentTime;


        if (Events::jPressed(GLFW_KEY_ESCAPE)) {
            Window::setShouldClose(true);
        }
        if (Events::jPressed(GLFW_KEY_TAB)) {
            Events::toogleCursor();
        }


        for (int i = 1; i <= 7;i++) {
            if (Events::jPressed(GLFW_KEY_0+i)) {
                choosenBlock = i;
            }
        }

        if (Events::jPressed(GLFW_KEY_F1)) {
            unsigned char* buffer = new unsigned char[chunks->volume * CHUNK_VOL];
            chunks->write(buffer);
            write_binary_file("world.bin",(const char*)buffer,chunks->volume * CHUNK_VOL);
            delete[] buffer;
            cout << "world saved in" << (chunks->volume * CHUNK_VOL) << "bytes" << endl;
        }

        if (Events::jPressed(GLFW_KEY_F2)) {
            unsigned char* buffer = new unsigned char[chunks->volume * CHUNK_VOL];
            read_binary_file("world.bin",(char*)buffer,chunks->volume * CHUNK_VOL);
            chunks->read(buffer);
            delete[] buffer;

            Lighting::onWorldLoaded();
        }




        if (Events::Pressed(GLFW_KEY_W)) {
            camera->position += camera->front * delta * speed;
        }
        if (Events::Pressed(GLFW_KEY_S)) {
            camera->position -= camera->front * delta * speed;
        }
        if (Events::Pressed(GLFW_KEY_D)) {
            camera->position += camera->right * delta * speed;
        }
        if (Events::Pressed(GLFW_KEY_A)) {
            camera->position -= camera->right * delta * speed;
        }
        if (Events::_cursor_locked){
            camY += -Events::deltaY / Window::height;
            camX += -Events::deltaX /Window::height;
            if (camY < -radians(89.0f)) {
                camY = -radians(89.0f);
            }
            if (camY > radians(89.0f)) {
                camY = radians(89.0f);
            }
            camera->rotation = mat4(1.0f);
            camera->rotate(camY,camX,0);
        }

        {
            vec3 end;
            vec3 norm;
            vec3 iend;
            voxel* vox = chunks->rayCast(camera->position,camera->front,10.0f,end,norm,iend);
            if (vox != nullptr) {
                lineBatch->box(iend.x+0.5f,iend.y+0.5f,iend.z+0.5f,1.01f,1.01f,1.01f,0,0,0,1);

                if (Events::jclicked(GLFW_MOUSE_BUTTON_1) && vox->id != 3) {
                    int x = (int) iend.x;
                    int y = (int) iend.y;
                    int z = (int) iend.z;
                    chunks->set(x,y,z,0);
                    Lighting::onBlockset(x,y,z,0);
                }


                if (Events::jclicked(GLFW_MOUSE_BUTTON_2)) {
                    int x = (int)(iend.x)+(int)(norm.x);
                    int y = (int)(iend.y)+(int)(norm.y);
                    int z = (int)(iend.z)+(int)(norm.z);
                    chunks->set(x,y,z,choosenBlock);
                    Lighting::onBlockset(x,y,z,choosenBlock);
                }
            }
        }


        Chunk* closes[27];
        for (size_t i = 0;i < chunks->volume;i++) {
            Chunk* chunk = chunks->chunks[i];
            if (!chunk->modified)
                continue;
            chunk->modified = false;
            if (meshes[i] != nullptr)
                delete meshes[i];
            for (int i = 0; i < 27;i++)
                closes[i] = nullptr;
            for (size_t j = 0;j < chunks->volume;j++) {
                Chunk* other = chunks->chunks[j];

                int ox = other->x - chunk->x;
                int oy = other->y - chunk->y;
                int oz = other->z - chunk->z;

                if (abs(ox) > 1 || abs(oy) > 1 || abs(oz) > 1)
                    continue;

                ox+=1;
                oy+=1;
                oz+=1;
                closes[(oy * 3 + oz) * 3 + ox] = other;
            }
            Mesh* mesh = renderer.render(chunk,(const Chunk**)closes);
            meshes[i] = mesh;
        }

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        //Draw VAO
        shader->use();
        shader->uniformMatrix("projview",camera->getProjection()*camera->getView());
        texture->bind();
        mat4 model(1.0f);
        for (size_t i = 0; i < chunks->volume; i++) {
            Chunk* chunk = chunks->chunks[i];
            Mesh* mesh = meshes[i];
            model = glm::translate(mat4(1.0f),vec3(chunk->x*CHUNK_W+0.5f,chunk->y*CHUNK_H+0.5f,chunk->z*CHUNK_D+0.5f));
            shader->uniformMatrix("model",model);
            mesh->draw(GL_TRIANGLES);
        }

        crosshairShader->use();
        crosshair->draw(GL_LINES);

        linesShader->use();
        linesShader->uniformMatrix("projview",camera->getProjection() * camera->getView());
        lineBatch->line(
            0.0f,0.0f,0.0f,
            0.0f,10.0f,0.0f,
            1.0f,0.0f,0.0f,1.0f
            );
        glLineWidth(2.0f);
        lineBatch->render();
        Window::swapBuffers();
        Events::glfwpullEvents();
    }

    Lighting::finalize();


    delete shader;
    delete texture;
    delete chunks;
    delete crosshair;
    delete crosshairShader;
    delete linesShader;
    delete lineBatch;

   Window::terminate();


    return 0;
}