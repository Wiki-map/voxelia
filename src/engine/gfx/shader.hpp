#pragma once

#include <cstdint>
#include <string>
#include "extern/cgm.hpp"

struct Shader {
    int32_t id;

    void init(std::string vertex_path,std::string fragment_path);

    void set_intv_uniform(std::string name,size_t count,int32_t* values);
    void set_vec3_uniform(std::string name,vec3 value);
    void set_mat4_uniform(std::string name,mat4 value);

    void set_int_uniform(std::string name,int32_t value);

    int32_t get_uniform_location(std::string name);

    void clean();
};

namespace gfx {
    void use_shader(Shader shader);
}