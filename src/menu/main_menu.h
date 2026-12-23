#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include <godot_cpp/classes/control.hpp>

namespace godot {

class MainMenu : public Control {
	GDCLASS(MainMenu, Control)

protected:
	static void _bind_methods();

public:
	void on_play_pressed();
	void on_quit_pressed();
};

}

#endif