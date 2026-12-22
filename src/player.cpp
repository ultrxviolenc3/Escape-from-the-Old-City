#include "player.h"
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <cmath>

using namespace godot;

void Player::_bind_methods() {
    ClassDB::bind_method(D_METHOD("get_speed"), &Player::get_speed);
    ClassDB::bind_method(D_METHOD("set_speed", "p_speed"), &Player::set_speed);
    ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "speed"), "set_speed", "get_speed");
}

Player::Player() {}
Player::~Player() {}

void Player::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }
    anim_sprite = get_node<AnimatedSprite2D>("AnimatedSprite2D");
}

void Player::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Input *input = Input::get_singleton();
    Vector2 raw_dir = Vector2(
        input->get_action_strength("move_right") - input->get_action_strength("move_left"),
        input->get_action_strength("move_down") - input->get_action_strength("move_up")
    );

    Vector2 move_dir = raw_dir;
    if (move_dir.length() > 0.0f) {
        move_dir = move_dir.normalized();
    }

    set_velocity(move_dir * speed);
    move_and_slide();

    update_animation(raw_dir);
}

void Player::update_animation(const Vector2 &raw_dir) {
    if (!anim_sprite) {
        return;
    }

    if (raw_dir.length() == 0.0f) {
        anim_sprite->play("idle");
        return;
    }

    // Проверяем, удерживается ли всё ещё направление, с которого начали движение
    bool keep_horizontal = (last_direction == StringName("left") && raw_dir.x < 0.0f) ||
                           (last_direction == StringName("right") && raw_dir.x > 0.0f);

    bool keep_vertical = (last_direction == StringName("up") && raw_dir.y < 0.0f) ||
                         (last_direction == StringName("down") && raw_dir.y > 0.0f);

    if (!keep_horizontal && !keep_vertical) {
        if (std::abs(raw_dir.x) >= std::abs(raw_dir.y)) {
            last_direction = (raw_dir.x > 0.0f) ? "right" : "left";
        } else {
            last_direction = (raw_dir.y > 0.0f) ? "down" : "up";
        }
    }

    anim_sprite->play(StringName("walk_") + last_direction);
}

void Player::set_speed(const float p_speed) {
    speed = p_speed;
}

float Player::get_speed() const {
    return speed;
}