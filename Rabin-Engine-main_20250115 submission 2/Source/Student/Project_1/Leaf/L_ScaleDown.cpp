#include <pch.h>
#include "L_ScaleDown.h"
#include "Agent/BehaviorAgent.h"

void L_ScaleDown::on_enter()
{
	const auto& bb = agent->get_blackboard();
	scale = bb.get_value<Vec3>("Current Scale");
	scrollChange = bb.get_value<int>("Scroll Change");
	BehaviorNode::on_leaf_enter();
}

void L_ScaleDown::on_update(float dt) {
	if (scrollChange < 0) {
		if ((scale * 0.9f).x > 1.5f && (scale * 0.9f).y > 1.5f && (scale * 0.9f).z >1.5f) {
			agent->set_scaling(scale * 0.9f);
			//std::cout << "new Scale applied! down!" << std::endl;
			on_success();
		}
		else {
			on_failure();
		}
	}
	else {
		on_failure();
	}

}
