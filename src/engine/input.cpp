#include "input.hpp"
#include <array>

namespace input {
    RGFW_window* win_ref;
}

void input::init(RGFW_window* win) {
    win_ref = win;
}

bool input::is_key_down(KeyboardKey key) {
    return RGFW_isKeyDown((uint8_t)key);
}
bool input::is_key_pressed(KeyboardKey key) {
    return RGFW_isKeyPressed((uint8_t)key);
}

vec2 input::get_mouse_position() {
    int32_t x = 0,y = 0;
    RGFW_window_getMouse(win_ref,&x,&y);
    return vec2((float)x,(float)y);
}