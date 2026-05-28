#version 330

in vec2 v_uv;
out vec4 frag_color;

uniform sampler2D color;
uniform sampler2D depth;

uniform int screen_width;
uniform int screen_height;

float offsetx = 4.0f / float(screen_width);
float offsety = 4.0f / float(screen_height);

float color_avg(vec3 color) {
    return (color.x + color.y + color.z) / 3.0f;
}

void main() {

    frag_color = texture(color,v_uv);
}