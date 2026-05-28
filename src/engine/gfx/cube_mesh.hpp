#pragma once

#include "extern/cgm.hpp"
#include "color.hpp"
#include "texture.hpp"
#include "shader.hpp"

#include <vector>

struct CubeMesh {
    struct Vertex {
        vec3 pos;
        uint32_t uv;
        uint32_t normal;
    };

    enum class NormalType {
        UP,
        DOWN,
        LEFT,
        RIGHT,
        FRONT,
        BACK
    };

    void init(Texture2D texture);
    void clean();

    void clear_data();

    void push_face(
        vec3 up,vec3 right,vec3 left,vec3 down,
        IRectangle texture_source,
        NormalType normal
    );

    void update_data();

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    uint32_t vao,vbo,ebo;

    uint32_t quad_count;

    Texture2D texture;
};

namespace gfx {
    void draw_mesh(Shader shader,const CubeMesh &m);
    void enable_face_culling();
    void disable_face_culling();
}