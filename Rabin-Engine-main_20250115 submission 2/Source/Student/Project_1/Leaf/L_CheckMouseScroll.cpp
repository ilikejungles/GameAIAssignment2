#include <pch.h>
#include "L_CheckMouseScroll.h"
#include "../Agent/BehaviorAgent.h"


void L_CheckMouseScroll::on_update(float dt) {
	int scrollChange = InputHandler::get_current_scroll_change();
	//std::cout << "change in scroll: " << scrollChange << std::endl;
	if (scrollChange < 0 || scrollChange > 0) {
		//std::cout << "managed to get into scroll change" << std::endl;
		auto& bb = agent->get_blackboard();
		bb.set_value("Scroll Change", scrollChange/abs(scrollChange));
		bb.set_value("Current Scale", agent->get_scaling());
		on_success();
	}
	else {
		auto& bb = agent->get_blackboard();
		bb.set_value("Scroll Change", 0);
		bb.set_value("Current Scale", agent->get_scaling());
		on_failure();
	}
	display_leaf_text();
}