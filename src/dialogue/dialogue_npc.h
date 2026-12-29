#pragma once
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/physics_body2d.hpp>
namespace godot {
class DialogueNPC : public Area2D {
    GDCLASS(DialogueNPC, Area2D)
    String path = "res://dialogue/guard.json", branch = "default";
    Array lines;
    int line = 0;
    double typed = 0;
    bool active = false, restore = false;
    ObjectID hero_id;
    Label *text = nullptr, *hint = nullptr, *next = nullptr;
    Control *panel = nullptr;
    AnimatedSprite2D *actor = nullptr;
    void animate(const StringName &name);
    void start(PhysicsBody2D *hero);
    void stop(bool finished);
    void show_line();
    bool nearest(PhysicsBody2D *hero);
protected:
    static void _bind_methods();
public:
    void set_dialogue_file(String v) {path=v;}
    String get_dialogue_file() const {return path;}
    void set_branch(String v) {branch=v;}
    String get_branch() const {return branch;}
    void _ready() override;
    void _physics_process(double dt) override;
    void _exit_tree() override;
};
}
