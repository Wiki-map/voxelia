#pragma once

#include <cstdint>
#include "extern/cgm.hpp"

struct Color {
    uint8_t r,g,b,a;
};

Color rgba(uint8_t r,uint8_t g,uint8_t b,uint8_t a);
Color rgb(uint8_t r,uint8_t g,uint8_t b);
vec4 frgba(Color c);
vec4 frgba(uint8_t r,uint8_t g,uint8_t b,uint8_t a);
uint32_t rgba_to_32(Color c);
uint32_t rgba_to_32(uint8_t r,uint8_t g,uint8_t b,uint8_t a);

namespace gfx {
    void clear_background(Color color);
};