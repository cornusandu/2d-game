#pragma once

#include "transform.hpp"
#include "render.hpp"
#include "../defs.hpp"

#include <cstddef>
#include <cassert>

using pos_t = int;

class Shape {
    public:
    virtual void render(void)                = 0;
    virtual void flush_to_buffer(void)       = 0;
    virtual void apply_transform(const Transform&) = 0;
    virtual Vertex* get_vertices(void)       = 0;
    virtual ~Shape() = default;
};

class Triangle : public Shape {
    public:
    Triangle(void);
    
    void render(void) override;
    void flush_to_buffer(void) override;
    void apply_transform(const Transform&) override;
    inline Vertex* get_vertices(void) override {
        return ADDRESS(this->vertices);
    }

    private:
        Vertex vertices[3];
};

inline Vertex center_of_mass(const Vertex* vertices, size_t count) {
    assert(vertices != nullptr);
    assert(count > 0);

    float sx = 0.0f;
    float sy = 0.0f;

    for (std::size_t i = 0; i < count; ++i) {
        sx += vertices[i].x;
        sy += vertices[i].y;
    }

    const float inv = 1.0f / static_cast<float>(count);

    return {
        sx * inv,
        sy * inv
    };
}
