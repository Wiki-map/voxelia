#include "color.hpp"

#include "extern/glad.h"

Color rgba(uint8_t r,uint8_t g,uint8_t b,uint8_t a) {
    return {r,g,b,a};
}

Color rgb(uint8_t r,uint8_t g,uint8_t b) {
    return rgba(r,g,b,255);
}

vec4 frgba(Color c) {
    return vec4((float)c.r/255.0f,(float)c.g/255.0f,(float)c.b/255.0f,(float)c.a/255.0f);
}

vec4 frgba(uint8_t r,uint8_t g,uint8_t b,uint8_t a) {
    return frgba(rgba(r,g,b,a));
}

uint32_t rgba_to_32(Color c) {
    uint32_t *p = (uint32_t*)&c;
    return *p;
}

uint32_t rgba_to_32(uint8_t r,uint8_t g,uint8_t b,uint8_t a) {
    return rgba_to_32(rgba(r,g,b,a));
}

void gfx::clear_background(Color color) {
    vec4 fcolor = frgba(color);
    glClearColor(fcolor.x,fcolor.y,fcolor.z,fcolor.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}