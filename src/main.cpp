#include "../include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "../include/render/render.hpp"
#include <iostream>

GLFWwindow* window = NULL;

void init_(void) {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(800, 600, "Test", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
}

int main() {
    init_();

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD init failed\n";
        return 1;
    }

    init_renderer();

    while (!glfwWindowShouldClose(window)) {
        //glClear(GL_COLOR_BUFFER_BIT);
        

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
}
