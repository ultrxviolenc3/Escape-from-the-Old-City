#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class SceneTransition : public Area2D {
    GDCLASS(SceneTransition, Area2D)

private:
    String target_scene;
    String door_id;

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _physics_process(double delta) override;

    void set_target_scene(String path);
    String get_target_scene() const;

    void set_door_id(String id);
    String get_door_id() const;
};
