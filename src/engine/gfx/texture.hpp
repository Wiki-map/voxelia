#pragma once

#include <cstdint>
#include <string>

#include "extern/cgm.hpp"
#include "shader.hpp"

struct Texture2D {
    int32_t width;
    int32_t height;
    uint32_t gl_id;
};

struct FrameBuffer {
    int32_t width;
    int32_t height;
    uint32_t color_id;
    uint32_t depth_id;
    uint32_t gl_id;
};

struct FrameBufferRenderObj {
    struct Vertex {
        vec2 pos;
        vec2 uv;
    };
    uint32_t vao,vbo;
};

namespace gfx {
    Texture2D load_texture(std::string path);
    void delete_texture(Texture2D tex);

    FrameBuffer create_frame_buffer(int32_t widht,int32_t height);
    void begin_frame_buffer_mode(FrameBuffer buffer);
    void end_frame_buffer_mode();
    void delete_frame_buffer(FrameBuffer buffer);

    FrameBufferRenderObj create_frame_buffer_render_obj();
    void draw_frame_buffer(Shader shader,FrameBufferRenderObj obj,FrameBuffer buffer);
    void delte_frame_buffer_render_obj(FrameBufferRenderObj obj);

    void viewport(int32_t width,int32_t height);
}