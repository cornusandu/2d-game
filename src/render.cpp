#include "../include/glad/glad.h"
#include "../include/render/render.hpp"


static std::vector<Vertex> cpuBuffer;
static size_t vertexCount = 0;

static GLuint vao = 0;
static GLuint vbo = 0;

static constexpr size_t MAX_VERTICES = 65536;


void init_renderer() {
    // Allocate CPU buffer once
    cpuBuffer.resize(MAX_VERTICES);
    vertexCount = 0;

    // Create GPU objects
    glCreateVertexArrays(1, &vao);
    glCreateBuffers(1, &vbo);

    // Allocate GPU buffer storage (empty for now)
    glNamedBufferData(
        vbo,
        MAX_VERTICES * sizeof(Vertex),
        nullptr,
        GL_STREAM_DRAW
    );

    // Attach VBO to VAO
    glVertexArrayVertexBuffer(vao, 0, vbo, 0, sizeof(Vertex));

    // Position attribute (location = 0)
    glEnableVertexArrayAttrib(vao, 0);
    glVertexArrayAttribFormat(
        vao, 0, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, x)
    );
    glVertexArrayAttribBinding(vao, 0, 0);

    // Color attribute (location = 1)
    glEnableVertexArrayAttrib(vao, 1);
    glVertexArrayAttribFormat(
        vao, 1, 4, GL_FLOAT, GL_FALSE, offsetof(Vertex, r)
    );
    glVertexArrayAttribBinding(vao, 1, 0);
}

void emit_vertex(const Vertex& v) {
    if (vertexCount >= MAX_VERTICES)
        return;

    cpuBuffer[vertexCount++] = v;
}

void flush() {
    if (vertexCount == 0)
        return;

    // Orphan GPU buffer (avoid stalls)
    glNamedBufferData(
        vbo,
        MAX_VERTICES * sizeof(Vertex),
        nullptr,
        GL_STREAM_DRAW
    );

    // Copy CPU buffer -> GPU buffer
    glNamedBufferSubData(
        vbo,
        0,
        vertexCount * sizeof(Vertex),
        cpuBuffer.data()
    );

    // Draw
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)vertexCount);

    // Clear CPU buffer
    std::memset(
        cpuBuffer.data(),
        0,
        vertexCount * sizeof(Vertex)
    );

    // Reset counter
    vertexCount = 0;
}
