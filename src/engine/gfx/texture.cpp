#include "texture.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "extern/stb_image.h"
#include "extern/glad.h"
#include "engine/window.hpp"

#include <iostream>

Texture2D gfx::load_texture(std::string path) {

    int32_t width,height,nr_channels;
    unsigned char *data = stbi_load(path.c_str(),&width,&height,&nr_channels,0);

    if (data == nullptr) {
        std::cerr<<"[ERROR]: failed to load texture :" << path << "\n";
        exit(-1);
    }

    uint32_t gl_id;
    glGenTextures(1,&gl_id);
    glBindTexture(GL_TEXTURE_2D,gl_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,(void*)data);

    stbi_image_free(data);

    std::cout<<"[INFO]: loaded texture with id : " << gl_id << "\n";

    return {width,height,gl_id};
}

void gfx::delete_texture(Texture2D tex) {
    glDeleteTextures(1,&tex.gl_id);
}

FrameBuffer gfx::create_frame_buffer(int32_t widht,int32_t height) {
    uint32_t gl_id;
    glGenFramebuffers(1,&gl_id);
    glBindFramebuffer(GL_FRAMEBUFFER,gl_id);

    uint32_t color_id;
    glGenTextures(1,&color_id);
    glBindTexture(GL_TEXTURE_2D,color_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,widht,height,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);

    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,color_id,0);

    uint32_t depth_id;
    glGenTextures(1,&depth_id);
    glBindTexture(GL_TEXTURE_2D,depth_id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);  

    glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT,widht,height,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_BYTE,nullptr);
    glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth_id,0);

    glBindTexture(GL_TEXTURE_2D,0);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr<<"[ERROR]: framebuffer couldn't be created\n";
        exit(-1);
    }

    glBindFramebuffer(GL_FRAMEBUFFER,0);

    std::cout<<"[INFO]: framebuffer was created wth id : " << gl_id << "\n";

    return {widht,height,color_id,depth_id,gl_id};
}

void gfx::delete_frame_buffer(FrameBuffer buffer) {
    glDeleteTextures(1,&buffer.color_id);
    glDeleteTextures(1,&buffer.depth_id);
    glDeleteFramebuffers(1,&buffer.gl_id);
}

void gfx::viewport(int32_t width,int32_t height) {
    glViewport(0,0,width,height);
}

FrameBufferRenderObj gfx::create_frame_buffer_render_obj() {
    uint32_t vbo,vao;
    glGenBuffers(1,&vbo);
    glBindBuffer(GL_ARRAY_BUFFER,vbo);

    glGenVertexArrays(1,&vao);
    glBindVertexArray(vao);

    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(FrameBufferRenderObj::Vertex),(void*) offsetof(FrameBufferRenderObj::Vertex,pos));
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(FrameBufferRenderObj::Vertex),(void*) offsetof(FrameBufferRenderObj::Vertex,uv));
    glEnableVertexAttribArray(1);

    FrameBufferRenderObj::Vertex vertices[6] = {
        {vec2(-1,1),vec2(0,1)},
        {vec2(-1,-1),vec2(0,0)},
        {vec2(1,1),vec2(1,1)},

        {vec2(-1,-1),vec2(0,0)},
        {vec2(1,-1),vec2(1,0)},
        {vec2(1,1),vec2(1,1)},
    };

    glBufferData(GL_ARRAY_BUFFER,sizeof(FrameBufferRenderObj::Vertex)*6,&vertices,GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);

    std::cout<<"[INFO]: created frame buffer render obj with buffer_id : " << vbo << "\n";

    return {vao,vbo};
}

void gfx::draw_frame_buffer(Shader shader,FrameBufferRenderObj obj,FrameBuffer buffer) {

    gfx::use_shader(shader);

    shader.set_int_uniform("screen_width",window::get_width());
    shader.set_int_uniform("screen_height",window::get_height());

    glBindVertexArray(obj.vao);
    glBindBuffer(GL_ARRAY_BUFFER,obj.vbo);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D,buffer.color_id);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D,buffer.depth_id);

    glActiveTexture(GL_TEXTURE0);

    glDrawArrays(GL_TRIANGLES,0,6);
}

void gfx::delte_frame_buffer_render_obj(FrameBufferRenderObj obj) {
    glDeleteVertexArrays(1,&obj.vao);
    glDeleteBuffers(1,&obj.vbo);
}

void gfx::begin_frame_buffer_mode(FrameBuffer buffer) {
    glBindFramebuffer(GL_FRAMEBUFFER,buffer.gl_id);
}
void gfx::end_frame_buffer_mode() {
    glBindFramebuffer(GL_FRAMEBUFFER,0);
}