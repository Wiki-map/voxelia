#include "cube_mesh.hpp"
#include "extern/glad.h"

void CubeMesh::init(Texture2D texture) {
    glGenVertexArrays(1,&this->vao);
    glGenBuffers(1,&this->vbo);
    glGenBuffers(1,&this->ebo);

    glBindVertexArray(this->vao);
    glBindBuffer(GL_ARRAY_BUFFER,this->vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,this->ebo);

    glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),(void*) offsetof(Vertex,pos));
    glEnableVertexAttribArray(0);

    glVertexAttribIPointer(1,1,GL_UNSIGNED_INT,sizeof(Vertex),(void*) offsetof(Vertex,uv));
    glEnableVertexAttribArray(1);

    glVertexAttribIPointer(2,1,GL_UNSIGNED_INT,sizeof(Vertex),(void*) offsetof(Vertex,normal));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);

    this->quad_count = 0;
    this->texture = texture;
}

void CubeMesh::clean() {
    glDeleteVertexArrays(1,&this->vao);
    glDeleteBuffers(1,&this->vbo);
    glDeleteBuffers(1,&this->ebo);
}


void CubeMesh::clear_data() {
    this->quad_count = 0;
}

static uint32_t get_ui32(uint16_t a,uint16_t b) {
    return a + (b << 16);
}

void CubeMesh::push_face(
    vec3 up,vec3 right,vec3 left,vec3 down,
    IRectangle texture_source,
    NormalType normal
) {

    uint16_t x = texture_source.x;
    uint16_t y = texture_source.y;
    uint16_t w = texture_source.w;
    uint16_t h = texture_source.h;

    uint32_t uv_up = get_ui32(x,y);
    uint32_t uv_right = get_ui32(x+w,y);
    uint32_t uv_left = get_ui32(x,y+h);
    uint32_t uv_down = get_ui32(x+w,y+h);

    this->vertices.push_back({up,uv_up,(uint32_t)normal});
    this->vertices.push_back({right,uv_right,(uint32_t)normal});
    this->vertices.push_back({left,uv_left,(uint32_t)normal});
    this->vertices.push_back({down,uv_down,(uint32_t)normal});


    //first triangle
    this->indices.push_back(quad_count*4 + 0);
    this->indices.push_back(quad_count*4 + 2);
    this->indices.push_back(quad_count*4 + 1);

    this->indices.push_back(quad_count*4 + 1);
    this->indices.push_back(quad_count*4 + 2);
    this->indices.push_back(quad_count*4 + 3);

    quad_count++;
}

void CubeMesh::update_data() {
    glBindBuffer(GL_ARRAY_BUFFER,this->vbo);
    glBufferData(GL_ARRAY_BUFFER,sizeof(Vertex)*quad_count*4,vertices.data(),GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,this->ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,sizeof(uint32_t)*quad_count*6,indices.data(),GL_STATIC_DRAW);
}

void gfx::draw_mesh(Shader shader,const CubeMesh &m) {

    gfx::use_shader(shader);

    shader.set_int_uniform("tex_width",m.texture.width);
    shader.set_int_uniform("tex_height",m.texture.height);

    glBindTexture(GL_TEXTURE_2D,m.texture.gl_id);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m.ebo);
    glDrawElements(GL_TRIANGLES,(int32_t)m.indices.size(),GL_UNSIGNED_INT,0);
}

void gfx::enable_face_culling() {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

void gfx::disable_face_culling() {
    glDisable(GL_CULL_FACE);
}