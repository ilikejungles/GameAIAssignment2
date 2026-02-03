#include <pch.h>
#include "L_CheckAKey.h"
#include "../Agent/BehaviorAgent.h"

//void L_CheckAKey::on_enter() {
//	//auto& bb = agent->get_blackboard();
//	//bb.set_value("A Pressed", false);
//	BehaviorNode::on_leaf_enter();
//}

void L_CheckAKey::on_update(float dt) {
	const auto keyState = InputHandler::get_current_state(KBKeys::A);
	//std::cout << "Checking A key" << std::endl;
	static bool hasBeenSet2 = false;
	if (keyState == InputHandler::InputState::PRESSED) {
		//std::cout << "A key Pressed!" << std::endl;
		auto& bb = agent->get_blackboard();
		bb.set_value("C Count", 0);
		//bb.set_value("A Pressed", 1);
		on_success();
	}
	else {
		//auto& bb = agent->get_blackboard();
		//if (hasBeenSet2 && bb.get_value<int>("A Pressed")) {
		//	on_failure();
		//}
		//bb.set_value("A Pressed", 0);
		on_failure();
	}
	display_leaf_text();
}