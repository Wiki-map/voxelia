#version 330

layout (location = 0) in vec3 a_pos;
layout (location = 1) in uint a_uv;
layout (location = 2) in uint a_norm;

out vec2 v_uv;
out vec3 v_norm;
out vec3 v_frag_pos;

uniform mat4 u_view;
uniform mat4 u_proj;

uniform int tex_width;
uniform int tex_height;

vec4 getcolor(uint id) {
    vec4 rez = vec4((id & uint(255)), (id & uint(65535)) >> 8, (id & uint(16777215)) >> 16, (id & uint(4294967295))>> 24);
    rez.x /= 255.0f;
    rez.y /= 255.0f;
    rez.z /= 255.0f;
    rez.w /= 255.0f;
    return rez;
}

vec3 normals[6] = vec3[](
    vec3(0,1,0),
    vec3(0,-1,0),
    vec3(-1,0,0),
    vec3(1,0,0),
    vec3(0,0,1),
    vec3(0,0,-1)
);

vec2 get_uv(uint uv) {
    uint x = uv & uint(65535);
    uint y = uv >> 16;
    float fx = float(x) / float(tex_width);
    float fy = float(y) / float(tex_height);
    return vec2(fx,fy);
}

void main() {
    gl_Position = vec4(a_pos,1.0) * u_view * u_proj;
    v_uv = get_uv(a_uv);
    v_frag_pos = a_pos;
    v_norm = normals[a_norm];
}