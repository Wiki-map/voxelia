#include "player.hpp"
#include "engine/input.hpp"
#include "engine/window.hpp"

void Player::init() {
    position = vec3(0,0,0);
    up = vec3(0,1,0);
    direction = vec3(0,0,1);

    pitch = 0;
    yaw = 0;

    last_mouse = {(float)window::get_width()/2,(float)window::get_height()/2};
    mouse_has_enterd = false;
}

void Player::update(float dt) {

    vec2 mouse = input::get_mouse_position();

    int offx = (int)mouse.x - (int)last_mouse.x;
    int offy = (int)last_mouse.y - (int)mouse.y;

    last_mouse = mouse;

    float sens = 0.1f;

    pitch += offy * sens;
    yaw += offx * sens;

    if (pitch > 89) pitch = 89;
    if (pitch < -89) pitch = -89;

    direction.x = cos(cgm::radians(yaw)) * cos(cgm::radians(pitch));
    direction.y = sin(cgm::radians(pitch));
    direction.z = sin(cgm::radians(yaw)) * cos(cgm::radians(pitch));

    direction2.x = cos(cgm::radians(yaw));
    direction2.z = sin(cgm::radians(yaw));
    direction2.y = 0;

    float speed = 10;
    if (input::is_key_down(KeyboardKey::CONTROLL)) speed += 5;
    if (input::is_key_down(KeyboardKey::SHIFTL)) speed -= 5;
    speed *= dt;

    if (input::is_key_down(KeyboardKey::W)) {
        position += direction2 * speed * 1.3f;
    }
    if (input::is_key_down(KeyboardKey::S)) {
        position -= direction2 * speed * 1.3f;
    }

    if (input::is_key_down(KeyboardKey::SPACE)) {
        position += up * speed;
    }
    if (input::is_key_down(KeyboardKey::SHIFTL)) {
        position -= up * speed;
    }

    if (input::is_key_down(KeyboardKey::A)) {
        vec3 right = cgm::normalize(cgm::cross(direction,up));
        position -= right * speed;
    }
    if (input::is_key_down(KeyboardKey::D)) {
        vec3 right = cgm::normalize(cgm::cross(direction,up));
        position += right * speed;
    }
}

vec3 Player::get_position() {
    return position;
}

vec3 Player::get_target() {
    return position + direction;
}