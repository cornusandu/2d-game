#pragma once

#include "transform.hpp"
#include "render.hpp"

using pos_t = int;

class Shape {

    virtual void render(void);
    virtual void flush_to_buffer(void);
    virtual void apply_transform(Transform);
    virtual Vertex* get_vertices(void);
};

class Triangle : Shape {
    Triangle(void);

    void render(void);
    void flush_to_buffer(void);
    void apply_transform(Transform);

    private:
        Vertex vertices[3];
};
