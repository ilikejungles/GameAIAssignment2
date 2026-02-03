#include <pch.h>
#include "L_Check0Key.h"
#include "../Agent/BehaviorAgent.h"


void L_Check0Key::on_update(float dt) {
	const auto keyState = InputHandler::get_current_state(KBKeys::ZERO);
	if (keyState == InputHandler::InputState::PRESSED) {
		auto& bb = agent->get_blackboard();
		bb.set_value("One Pressed", 0);
		on_success();
	}
	else {
		on_failure();
	}
	display_leaf_text();
}