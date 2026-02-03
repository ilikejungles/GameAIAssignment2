#include <pch.h>
#include "L_EnterOne.h"
#include "../Agent/BehaviorAgent.h"


void L_EnterOne::on_update(float dt) {
	auto& bb = agent->get_blackboard();
	int rave = bb.get_value<int>("One Pressed");
	if (rave == 1) {
		bb.set_value("Raving", 1);
		bb.set_value("Vibing", 0);
		on_success();
	}
	else {
		on_failure();
	}
	display_leaf_text();
}