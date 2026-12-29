#include "dialogue_npc.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/json.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
using namespace godot;

void DialogueNPC::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_dialogue_file","path"),&DialogueNPC::set_dialogue_file);
    ClassDB::bind_method(D_METHOD("get_dialogue_file"),&DialogueNPC::get_dialogue_file);
    ClassDB::bind_method(D_METHOD("set_branch","value"),&DialogueNPC::set_branch);
    ClassDB::bind_method(D_METHOD("get_branch"),&DialogueNPC::get_branch);
    ADD_PROPERTY(PropertyInfo(Variant::STRING,"dialogue_file",PROPERTY_HINT_FILE,"*.json"),"set_dialogue_file","get_dialogue_file");
    ADD_PROPERTY(PropertyInfo(Variant::STRING,"branch"),"set_branch","get_branch");
    ADD_SIGNAL(MethodInfo("dialogue_finished",PropertyInfo(Variant::STRING,"branch")));
}

void DialogueNPC::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;
    add_to_group("dialogue_npcs");
    set_physics_process_priority(-100);
    actor=get_node<AnimatedSprite2D>("Actor");
    hint=get_node<Label>("Hint");
    panel=get_node<Control>("UI/Box");
    text=get_node<Label>("UI/Box/Line");
    next=get_node<Label>("UI/Box/Next");
    panel->hide();
    hint->hide();
    animate("idle");
}

void DialogueNPC::animate(const StringName &name) {
    auto frames=actor->get_sprite_frames();
    if (frames.is_valid() && frames->has_animation(name)) actor->play(name);
}

bool DialogueNPC::nearest(PhysicsBody2D *hero) {
    if (!hero || !overlaps_body(hero)) return false;
    auto list=get_tree()->get_nodes_in_group("dialogue_npcs");
    auto pos=hero->get_global_position();
    DialogueNPC *best=nullptr;
    for (int i=0;i<list.size();++i) {
        Object *node=list[i];
        auto *npc=Object::cast_to<DialogueNPC>(node);
        if (!npc || !npc->can_process() || !npc->overlaps_body(hero)) continue;
        if (!best || pos.distance_squared_to(npc->get_global_position()) <
                     pos.distance_squared_to(best->get_global_position())) best=npc;
    }
    return best==this;
}

void DialogueNPC::start(PhysicsBody2D *hero) {
    auto data=JSON::parse_string(FileAccess::get_file_as_string(path));
    if (data.get_type()!=Variant::DICTIONARY) {
        UtilityFunctions::push_error("Invalid dialogue JSON: ",path); return;
    }
    Dictionary d=data;
    Variant chosen=d.get(branch,Variant());
    if (chosen.get_type()!=Variant::ARRAY || Array(chosen).is_empty()) {
        UtilityFunctions::push_error("Empty dialogue branch: ",branch," in ",path); return;
    }
    lines=chosen;
    for (int i=0;i<lines.size();++i) {
        if (lines[i].get_type()!=Variant::STRING || String(lines[i]).is_empty()) {
            UtilityFunctions::push_error("Invalid dialogue line: ",i); return;
        }
    }
    panel->get_node<Label>("Name")->set_text(d.get("name","NPC"));
    hero_id=ObjectID(hero->get_instance_id());
    restore=hero->is_physics_processing();
    hero->set_physics_process(false);
    auto *sprite=Object::cast_to<AnimatedSprite2D>(hero->get_node_or_null("AnimatedSprite2D"));
    if (sprite && sprite->get_sprite_frames().is_valid() && sprite->get_sprite_frames()->has_animation("idle")) sprite->play("idle");
    active=true;
    get_tree()->set_meta("dialogue_active",true);
    hint->hide();
    panel->show();
    line=0;
    show_line();
}

void DialogueNPC::show_line() {
    text->set_text(lines[line]);
    typed=0;
    text->set_visible_characters(0);
    next->set_text("E  >>");
    animate("talk");
}

void DialogueNPC::stop(bool finished) {
    if (!active) return;
    active=false;
    auto *hero=Object::cast_to<Node>(ObjectDB::get_instance(hero_id));
    if (hero) hero->set_physics_process(restore);
    get_tree()->remove_meta("dialogue_active");
    if (!is_inside_tree() || !panel->is_inside_tree()) return;
    panel->hide();
    animate("idle");
    if (finished) emit_signal("dialogue_finished",branch);
}

void DialogueNPC::_exit_tree() {
    if (active) stop(false);
}

void DialogueNPC::_physics_process(double dt) {
    if (!panel) return;
    auto *tree=get_tree();
    auto *input=Input::get_singleton();
    auto *hero=Object::cast_to<PhysicsBody2D>(tree->get_first_node_in_group("player"));
    if (active && (!hero || hero->get_instance_id()!=uint64_t(hero_id))) { stop(false); return; }
    const int64_t tick=tree->get_frame();
    if (!active) {
        bool near=!tree->has_meta("dialogue_active") && nearest(hero);
        hint->set_visible(near);
        if (!near || int64_t(tree->get_meta("dialogue_tick",-1))==tick) return;
        tree->set_meta("dialogue_tick",tick);
        if (input->is_action_just_pressed("interact")) start(hero);
        return;
    }
    tree->set_meta("dialogue_tick",tick);
    if (input->is_action_just_pressed("ui_cancel")) {stop(false);return;}
    int count=text->get_text().length();
    bool pressed=input->is_action_just_pressed("interact");
    if (typed<count) {
        typed=pressed ? count : typed+dt*32.0;
        text->set_visible_characters(typed>=count ? -1 : int(typed));
        if (typed>=count) {
            animate("idle");
            next->set_text(line + 1 < lines.size() ? "E  >" : "E  X");
        }
    } else if (pressed) {
        if (++line<lines.size()) show_line();
        else stop(true);
    }
}
