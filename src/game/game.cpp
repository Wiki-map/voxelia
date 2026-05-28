#include "game.hpp"

#include <iostream>
#include "engine/window.hpp"
#include "engine/input.hpp"
#include "engine/gfx/color.hpp"
#include "engine/gfx/shader.hpp"
#include "engine/gfx/cube_mesh.hpp"
#include "engine/gfx/camera.hpp"
#include "player.hpp"
#include "worldgen/chunk.hpp"

#include "extern/fast_noise.hpp"

Shader shader;
Shader f_shader;
Camera camera;
Player player;
Texture2D texture;
FrameBuffer fbuffer;
FrameBufferRenderObj fobj;

Chunk chunk;

void on_resize();

void init() {
    window::init("Voxelia",1280,720);
    window::set_resize_callback(on_resize);
    gfx::enable_face_culling();

    shader.init(SHADER_PATH "vertex.glsl", SHADER_PATH "fragment.glsl");
    f_shader.init(SHADER_PATH "framebuffer_vertex.glsl",SHADER_PATH "framebuffer_fragment.glsl");
    f_shader.set_int_uniform("color",0);
    f_shader.set_int_uniform("depth",1);

    texture = gfx::load_texture(RESOURCE_PATH "main.png");
    fbuffer = gfx::create_frame_buffer(window::get_width(),window::get_height());
    fobj = gfx::create_frame_buffer_render_obj();

    chunk.init(vec3(0,0,0),texture);

    FastNoiseLite noise;
    noise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
    noise.SetFrequency(0.02);
    auto noise_fun = [&](float x,float z) -> int32_t {
        return noise.GetNoise(x,z)*10 + 10;
    };

    chunk.generate_data(noise_fun);
    chunk.generate_mesh();

    player.init();

    camera.eye = vec3(0,0,0);
    camera.target = vec3(0,0,1);
    camera.near = 0.1f;
    camera.far = 100000;
    camera.aspect = window::get_aspect();
    camera.fov = 60;
}

void on_resize() {
    gfx::delete_frame_buffer(fbuffer);
    fbuffer = gfx::create_frame_buffer(window::get_width(),window::get_height());
    gfx::viewport(window::get_width(),window::get_height());
}

void update(float dt) {
    window::poll_events();
    window::opengl_swap_buffers();
    player.update(dt);
}

void draw() {
    gfx::begin_frame_buffer_mode(fbuffer);

        gfx::clear_background(rgb(149, 186, 255));

        camera.eye = player.get_position();
        camera.target = player.get_target();
        camera.aspect = window::get_aspect();

        shader.set_mat4_uniform("u_view",gfx::get_camera_view(camera));
        shader.set_mat4_uniform("u_proj",gfx::get_camera_perspectiv(camera));

        gfx::draw_mesh(shader,chunk.mesh);

    gfx::end_frame_buffer_mode();

    gfx::clear_background(rgb(0, 0, 0));
    gfx::draw_frame_buffer(f_shader,fobj,fbuffer);
}

void clean() {
    chunk.clean();
    shader.clean();
    f_shader.clean();
    gfx::delete_texture(texture);
    gfx::delete_frame_buffer(fbuffer);
    gfx::delte_frame_buffer_render_obj(fobj);
    window::clean();
}

void run_game() {
    init();

    while (window::should_close() == false) {
        update(window::get_delta_time());
        draw();
    }

    clean();
}