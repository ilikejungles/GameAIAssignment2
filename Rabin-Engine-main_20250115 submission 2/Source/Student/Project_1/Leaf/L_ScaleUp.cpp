#include <pch.h>
#include "L_ScaleUp.h"
#include "Agent/BehaviorAgent.h"

void L_ScaleUp::on_enter()
{
	const auto& bb = agent->get_blackboard();
	scale = bb.get_value<Vec3>("Current Scale");
	scrollChange = bb.get_value<int>("Scroll Change");
    BehaviorNode::on_leaf_enter();
}

void L_ScaleUp::on_update(float dt) {
	//std::cout << "inside scale up" << std::endl;
	//std::cout << "scale x: " << scale.x << " y: " << scale.y << " z: " << scale.z << std::endl;
	//std::cout << scrollChange << std::endl;
	if (scrollChange > 0) {
		if ((scale * 1.05f).x < 5.f && (scale * 1.05f).y < 5.f && (scale * 1.05f).z < 5.f) {
			agent->set_scaling(scale * 1.1f);
			//std::cout << "new Scale applied! up!" << std::endl;
			on_success();
		}
		else {
			on_failure();
		}
	}
	else {
		on_failure();
	}
	display_leaf_text();

}
