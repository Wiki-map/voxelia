#pragma once

#include <cstdint>
#include <functional>

#include "../extern/cgm.hpp"

namespace window {

    void init(std::string title,uint32_t width,uint32_t height);
    bool should_close();
    void opengl_swap_buffers();
    void poll_events();

    void set_resize_callback(std::function<void()> resize_callback);

    void clean();

    uint32_t get_width();
    uint32_t get_height();
    vec2 get_dimensions();
    float get_aspect();

    float get_delta_time();
    int32_t get_fps();
};