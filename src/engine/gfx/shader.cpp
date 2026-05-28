#include "shader.hpp"
#include "extern/glad.h"
#include <iostream>
#include <fstream>
#include <sstream>

static std::string get_file_content(std::string path) {
    std::ifstream file(path);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

static void check_shader_error(uint32_t shader, int32_t type) {
    int32_t succes;
    char info_log[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &succes);

    if (!succes) {
        glGetShaderInfoLog(shader, 512, NULL, info_log);
        if (type == GL_VERTEX_SHADER) {
            std::cerr<<"[ERROR]: vertex shader error: "<<info_log<<"\n";
        }
        else {
            std::cerr<<"[ERROR]: fragment shader error: "<<info_log<<"\n";
        }
        exit(-1);
    }
}

void Shader::init(std::string vertex_path,std::string fragment_path) {

    std::string vertex_source = get_file_content(vertex_path);
    std::string fragment_source = get_file_content(fragment_path);

    const char* vertex_source_cstr = vertex_source.c_str();
    const char* fragment_source_cstr = fragment_source.c_str();

    uint32_t vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader,1,&vertex_source_cstr,NULL);
    glCompileShader(vertex_shader);

    check_shader_error(vertex_shader,GL_VERTEX_SHADER);


    uint32_t fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader,1,&fragment_source_cstr,NULL);
    glCompileShader(fragment_shader);

    check_shader_error(fragment_shader,GL_FRAGMENT_SHADER);

    this->id = glCreateProgram();
    glAttachShader(this->id,vertex_shader);
    glAttachShader(this->id,fragment_shader);
    glLinkProgram(this->id);

    int32_t error;
    glGetProgramiv(this->id,GL_LINK_STATUS,&error);
    if (error == GL_FALSE) {
        std::cerr<<"[ERROR]: program linking failed\n";
        char buffer[512];
        glGetProgramInfoLog(this->id,512,NULL,buffer);
        std::cerr<<buffer<<"\n";
        exit(-1);
    }

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    std::cout<<"[INFO]: a shader was created with gl_id: "<<this->id<<"\n";
}

int32_t Shader::get_uniform_location(std::string name) {
    return glGetUniformLocation(this->id,name.c_str());
}

void Shader::set_intv_uniform(std::string name,size_t count,int32_t* values) {
    gfx::use_shader(*this);
    glUniform1iv(this->get_uniform_location(name),(::GLsizei)count,values);
}

void Shader::set_vec3_uniform(std::string name,vec3 value) {
    gfx::use_shader(*this);
    glUniform3fv(this->get_uniform_location(name),1,cgm::valueptr(&value));
}

void Shader::set_mat4_uniform(std::string name,mat4 value) {
    gfx::use_shader(*this);
    glUniformMatrix4fv(this->get_uniform_location(name),1,GL_FALSE,&value.v[0]);
}

void Shader::set_int_uniform(std::string name,int32_t value) {
    gfx::use_shader(*this);
    glUniform1i(this->get_uniform_location(name),value);
}

void Shader::clean() {
    glDeleteProgram(this->id);
}

void gfx::use_shader(Shader shader) {
    glUseProgram(shader.id);
}