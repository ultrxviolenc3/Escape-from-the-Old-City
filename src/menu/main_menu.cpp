#include "main_menu.h"
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

void MainMenu::_bind_methods() {
	ClassDB::bind_method(D_METHOD("on_play_pressed"), &MainMenu::on_play_pressed);
	ClassDB::bind_method(D_METHOD("on_quit_pressed"), &MainMenu::on_quit_pressed);
}

void MainMenu::on_play_pressed() {
	get_tree()->change_scene_to_file("res://world.tscn");
}

void MainMenu::on_quit_pressed() {
	get_tree()->quit();
}