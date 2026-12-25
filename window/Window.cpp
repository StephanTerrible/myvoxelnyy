#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Window.h"
using namespace std;


GLFWwindow* Window::window;
int Window::width = 0;
int Window::height = 0;

int Window::initialize(int width,int height,const char* title) {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_RESIZABLE,GL_FALSE);

    window = glfwCreateWindow(width,height,title,nullptr,nullptr);
    if (window == nullptr) { 
        cerr << "Failed to create GLFW window" << endl;
        return -1;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        cerr << "Failed to initialize GLEW" << endl;
        return -1;
    }
    glViewport(0,0,width,height);
    Window::width = width;
    Window::height = height;
    return 0;
}

void Window::setCursorMode(int mode) {
    glfwSetInputMode(window,GLFW_CURSOR,mode);
}

void Window::terminate() {
    glfwTerminate();
}

bool Window::isShouldClose() {
    return glfwWindowShouldClose(window);
}

void Window::setShouldClose(bool flag) {
    glfwSetWindowShouldClose(window,flag);
}

void Window::swapBuffers() {
    glfwSwapBuffers(window);
}