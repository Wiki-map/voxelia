#pragma once

#include "extern/cgm.hpp"

struct Player {
    vec3 position;
    vec3 direction;
    vec3 up;

    vec3 direction2;

    float pitch,yaw;

    vec2 last_mouse;
    bool mouse_has_enterd;

    void init();
    void update(float dt);
    vec3 get_position();
    vec3 get_target();
};