#ifndef PLAYER_H
#define PLAYER_H

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/string_name.hpp>

namespace godot {

    class Player : public CharacterBody2D {
        GDCLASS(Player, CharacterBody2D)

    private:
        float speed = 150.0f;
        AnimatedSprite2D *anim_sprite = nullptr;
        StringName last_direction = "down";

        void update_animation(const Vector2 &input_dir);

    protected:
        static void _bind_methods();

    public:
        Player();
        ~Player();

        void _ready() override;
        void _physics_process(double delta) override;

        void set_speed(const float p_speed);
        float get_speed() const;
    };

}

#endif // PLAYER_H