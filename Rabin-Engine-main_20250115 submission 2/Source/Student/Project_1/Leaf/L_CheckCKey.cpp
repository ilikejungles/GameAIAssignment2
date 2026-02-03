#include <pch.h>
#include "L_CheckCKey.h"
#include "../Agent/BehaviorAgent.h"

//void L_CheckCKey::on_enter() {
//	//auto& bb = agent->get_blackboard();
//	//bb.set_value("C Pressed", false);
//	BehaviorNode::on_leaf_enter();
//}

void L_CheckCKey::on_update(float dt) {
	const auto keyState = InputHandler::get_key_triggered(KBKeys::C);
	//std::cout << "Checking C key" << std::endl;
	//static bool holding = false;
	auto& bb = agent->get_blackboard();
	if (keyState == InputHandler::InputState::PRESSED) {
		std::cout << "C triggered once(L check C key Node)" << std::endl;
		int currAmount = bb.get_value<int>("C Count");
		
		currAmount++;

		if (currAmount <= 4) {
			bb.set_value("C Count", currAmount);
		}
		std::cout << "C count: " << currAmount << std::endl;
		on_success();
	}
	else {
		//holding = false;
		on_failure();
	}
	display_leaf_text();
}