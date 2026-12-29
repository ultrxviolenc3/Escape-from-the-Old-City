#include "scene_transition.h"
#include <godot_cpp/classes/label.hpp>

#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/marker2d.hpp>
#include <godot_cpp/classes/physics_body2d.hpp>

void SceneTransition::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_target_scene", "path"),
                         &SceneTransition::set_target_scene);

    ClassDB::bind_method(D_METHOD("get_target_scene"),
                         &SceneTransition::get_target_scene);

    ClassDB::bind_method(D_METHOD("set_door_id", "id"),
                         &SceneTransition::set_door_id);

    ClassDB::bind_method(D_METHOD("get_door_id"),
                         &SceneTransition::get_door_id);

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "target_scene",
                     PROPERTY_HINT_FILE, "*.tscn"),
        "set_target_scene", "get_target_scene"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "door_id"),
        "set_door_id", "get_door_id"
    );
}


void SceneTransition::_ready() {
    if (Engine::get_singleton()->is_editor_hint())
        return;

    SceneTree *tree = get_tree();

    if (!tree->has_meta("last_door"))
        return;

    String last_door = tree->get_meta("last_door");

    if (last_door != door_id || door_id.is_empty())
        return;

    auto *player = Object::cast_to<PhysicsBody2D>(
        tree->get_first_node_in_group("player")
    );

    auto *spawn = Object::cast_to<Marker2D>(
        get_node_or_null("SpawnPoint")
    );

    if (player && spawn) {
        player->set_global_position(
            spawn->get_global_position()
        );

        tree->remove_meta("last_door");
    }
}


void SceneTransition::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint())
        return;


    auto *player = Object::cast_to<PhysicsBody2D>(
        get_tree()->get_first_node_in_group("player")
    );

    bool nearby = player && overlaps_body(player);
    auto *hint = Object::cast_to<Label>(get_node_or_null("Hint"));

    if (get_tree()->has_meta("dialogue_active") ||
        int64_t(get_tree()->get_meta("dialogue_tick", -1))
            == get_tree()->get_frame()) {
        nearby = false;
            }

    if (hint) hint->set_visible(nearby);

    if (nearby && Input::get_singleton()->is_action_just_pressed("interact")
        && !target_scene.is_empty() && !door_id.is_empty()) {

        SceneTree *tree = get_tree();

        tree->set_meta("last_door", door_id);

        if (tree->change_scene_to_file(target_scene) != OK)
            tree->remove_meta("last_door");
    }
}

void SceneTransition::set_target_scene(String path) {
    target_scene = path;
}

String SceneTransition::get_target_scene() const {
    return target_scene;
}

void SceneTransition::set_door_id(String id) {
    door_id = id;
}

String SceneTransition::get_door_id() const {
    return door_id;
}
