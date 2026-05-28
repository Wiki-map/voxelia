#pragma once

#include "extern/cgm.hpp"
#include "shader.hpp"

struct Camera {
    vec3 eye;
    vec3 target;
    float fov,near,far,aspect;
};

namespace gfx {
    mat4 get_camera_matrix(Camera camera);
    mat4 get_camera_view(Camera camera);
    mat4 get_camera_perspectiv(Camera camera);
}