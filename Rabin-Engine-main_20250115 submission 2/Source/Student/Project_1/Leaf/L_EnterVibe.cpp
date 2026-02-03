#include <pch.h>
#include "L_EnterVibe.h"
#include "../Agent/BehaviorAgent.h"


void L_EnterVibe::on_update(float dt) {
	auto& bb = agent->get_blackboard();
	int rave = bb.get_value<int>("One Pressed");
	if (rave == 0) {
		bb.set_value("Raving", 0);
		bb.set_value("Vibing", 1);
		on_success();
	}
	else {
		on_failure();
	}
	display_leaf_text();
}