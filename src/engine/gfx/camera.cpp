#include "camera.hpp"
#include "engine/window.hpp"

mat4 gfx::get_camera_view(Camera camera) {
    vec3 up = {0,1,0};
    return cgm::lookat(camera.eye,camera.target,up);
}

mat4 gfx::get_camera_perspectiv(Camera camera) {
    return cgm::perspective(cgm::radians(camera.fov),camera.aspect,camera.near,camera.far);
}

mat4 gfx::get_camera_matrix(Camera camera) {
    return get_camera_view(camera) * get_camera_perspectiv(camera);
}