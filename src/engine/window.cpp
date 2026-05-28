#include "window.hpp"
#include "extern/glad.h"
#define RGFW_OPENGL
#include "extern/rgfw.h"

#include "input.hpp"

#include <iostream>
#include <chrono>
#include <functional>

namespace window {
    struct {
        RGFW_window* window;
        uint32_t width;
        uint32_t height;

        struct {
            std::chrono::time_point<std::chrono::system_clock> last_frame;
            float dt;

            int32_t fps;
            int32_t fps_count;
            time_t last_fps;
        }time;

        std::function<void()> resize_callback;
        bool resize_callback_dose_exist;
    }context;
}

void window::init(std::string title,uint32_t width,uint32_t height) {
    RGFW_glHints* hints = RGFW_getGlobalHints_OpenGL();
    hints->major = 3;
    hints->minor = 3;
    RGFW_setGlobalHints_OpenGL(hints);

    context.window = RGFW_createWindow(title.c_str(),0,0,width,height,RGFW_windowCenter | RGFW_windowOpenGL | RGFW_windowCenterCursor | RGFW_windowRawMouse);
    RGFW_window_setExitKey(context.window,RGFW_keyEscape);

    RGFW_window_makeCurrentContext_OpenGL(context.window);

    RGFW_window_swapInterval_OpenGL(context.window,1);

    int glad_rez = gladLoadGL((GLADloadfunc)RGFW_getProcAddress_OpenGL);

    if (glad_rez == false) {
        std::cerr<<"[ERROR]: Can't load opengl..";
        exit(-1);
    }

    glEnable(GL_DEPTH_TEST);

    std::cout<<"[INFO]: Loaded opengl, version: "<< GLAD_VERSION_MAJOR(glad_rez)<<","<< GLAD_VERSION_MINOR(glad_rez)<<"\n";

    context.width = width;
    context.height = height;

    glViewport(0,0,width,height);

    input::init(context.window);

    context.time.dt = 0;
    context.time.last_frame = std::chrono::system_clock::now();
    context.time.last_fps = time(0);
    context.time.fps_count = 0;
    context.time.fps = 0;

    context.resize_callback_dose_exist = false;
}

void window::set_resize_callback(std::function<void()> resize_callback) {
    context.resize_callback = resize_callback;
    context.resize_callback_dose_exist = true;
}

bool window::should_close() {
    {
        std::chrono::time_point<std::chrono::system_clock> T2 = std::chrono::system_clock::now();
        context.time.dt = (float) std::chrono::duration_cast<std::chrono::milliseconds>(T2 - context.time.last_frame).count();
        context.time.last_frame = std::chrono::system_clock::now();

        context.time.fps_count++;
        if (context.time.last_fps != time(0)) {
            context.time.fps = context.time.fps_count;
            context.time.fps_count = 0;
            context.time.last_fps = time(0);
        }
    }

    return RGFW_window_shouldClose(context.window);
}

void window::opengl_swap_buffers() {
    RGFW_window_swapBuffers_OpenGL(context.window);
}

void window::poll_events() {
    RGFW_pollEvents();

    int32_t nwindth = 0,nheight = 0;

    RGFW_window_getSize(context.window,&nwindth,&nheight);

    if (nwindth != context.width || nheight != context.height) {
        context.width = nwindth;
        context.height = nheight;
        if (context.resize_callback_dose_exist) context.resize_callback();
    }

}

void window::clean() {
    RGFW_window_close(context.window);
}

uint32_t window::get_width() {
    return context.width;
}

uint32_t window::get_height() {
    return context.height;
}

vec2 window::get_dimensions() {
    return vec2((float)context.width,(float)context.height);
}

float window::get_aspect() {
    return (float)context.width / (float)context.height;
}

float window::get_delta_time() {
    return context.time.dt / 1000.0f;
}

int32_t window::get_fps() {
    return context.time.fps;
}