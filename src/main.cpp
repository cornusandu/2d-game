#include "../include/glad/glad.h"
#include <GLFW/glfw3.h>

#include "../include/render/render.hpp"
#include "../include/render/shapes.hpp"
#include "../include/game/states.hpp"

#include <iostream>
#include <cstdlib>
#include <unistd.h>


GLFWwindow* window = nullptr;
GLuint shaderProgram = 0;
GameState state = GameState::STATE_UNKNOWN;


static GLuint compile_shader(GLenum type, const char* src) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "Shader compile error:\n" << log << "\n";
        std::exit(EXIT_FAILURE);
    }

    return shader;
}

static GLuint create_program(const char* vs_src, const char* fs_src) {
    GLuint vs = compile_shader(GL_VERTEX_SHADER, vs_src);
    GLuint fs = compile_shader(GL_FRAGMENT_SHADER, fs_src);

    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);

    GLint ok = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(prog, sizeof(log), nullptr, log);
        std::cerr << "Program link error:\n" << log << "\n";
        std::exit(EXIT_FAILURE);
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

// ------------------------------------------------------------
// GLFW init
// ------------------------------------------------------------
static void init_window() {
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        std::exit(EXIT_FAILURE);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
    window = glfwCreateWindow(800, 600, "Test", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        std::exit(EXIT_FAILURE);
    }
    
    glfwMakeContextCurrent(window);
    glfwSwapInterval(0);  // disable VSync
}

// ------------------------------------------------------------
// Main
// ------------------------------------------------------------
int main() {
    state = GameState::STATE_INITIALISING;
    init_window();

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD init failed\n";
        return 1;
    }

    // Set viewport (CRITICAL)
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    glViewport(0, 0, w, h);

    // Init renderer (VAO/VBO)
    init_renderer();


    constexpr char vs_src[] = R"(#version 450 core
        layout (location = 0) in vec2 in_pos;
        layout (location = 1) in vec4 in_color;

        out vec4 v_color;

        void main() {
            gl_Position = vec4(in_pos, 0.0, 1.0);
            v_color = in_color;
        }
    )";

    constexpr char fs_src[] = R"(#version 450 core
        in vec4 v_color;
        out vec4 FragColor;

        void main() {
            FragColor = v_color;
        }
    )";

    shaderProgram = create_program(vs_src, fs_src);
    glUseProgram(shaderProgram);


    Triangle tr;
    tr.get_vertices()[0] = { -0.5f, -0.5f, 1, 0, 0, 1 };
    tr.get_vertices()[1] = {  0.5f, -0.5f, 0, 1, 0, 1 };
    tr.get_vertices()[2] = {  0.0f,  0.5f, 0, 0, 1, 1 };

    double lastTime = glfwGetTime();
    int frameCount = 0;

    double realLastTime = glfwGetTime();
    double dt = 1/60;

    while (!glfwWindowShouldClose(window)) {
        dt = glfwGetTime() - realLastTime;
        realLastTime = glfwGetTime();

        state = GameState::STATE_RUNNING_RENDERING;

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        tr.render();

        glfwSwapBuffers(window);
        glfwPollEvents();

        state = GameState::STATE_COMPUTING;

        frameCount++;
        double currentTime = glfwGetTime();

        Vertex center = center_of_mass(tr.get_vertices(), 3);
        Transform transform = {0.0f, 0.0f, center.x, center.y, 0.6f * dt};
        tr.apply_transform(transform);

        if (currentTime - lastTime >= 1.0) {
            double fps = frameCount / (currentTime - lastTime);
            printf("FPS: %lf\n", fps);
        
            frameCount = 0;
            lastTime = currentTime;
        }
    }

    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}