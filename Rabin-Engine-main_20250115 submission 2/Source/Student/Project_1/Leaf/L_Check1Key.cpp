#include <pch.h>
#include "L_Check1Key.h"
#include "../Agent/BehaviorAgent.h"


void L_Check1Key::on_update(float dt) {
	//std::cout << "Checking key one" << std::endl;
	const auto keyState = InputHandler::get_current_state(KBKeys::ONE);
	if (keyState == InputHandler::InputState::PRESSED) {
		//std::cout << "one registered" << std::endl;
		auto& bb = agent->get_blackboard();
		bb.set_value("One Pressed", 1);
		on_success();
	}
	else {
		on_failure();
	}
	display_leaf_text();
}