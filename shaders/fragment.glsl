#version 330

in vec2 v_uv;
in vec3 v_norm;
in vec3 v_frag_pos;

out vec4 frag_color;

uniform sampler2D tex;

vec3 light_pos = vec3(100,100,50);

void main() {
    vec4 color = texture(tex,v_uv);

    vec3 ambient = vec3(0.6);

    vec3 norm = normalize(v_norm);
    vec3 light_dir = normalize(light_pos - v_frag_pos);

    float diff = dot(norm,light_dir)*0.5 + 0.5;
    vec3 rezult = vec3(diff) * 0.5 + ambient;

    frag_color = color * vec4(rezult,1.0f);
}