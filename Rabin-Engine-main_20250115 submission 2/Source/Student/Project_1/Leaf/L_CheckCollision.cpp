#include <pch.h>
#include "L_CheckCollision.h"
#include "../Agent/BehaviorAgent.h"


void L_CheckCollision::on_update(float dt) {
	std::vector<Agent*> other;
	float radius = 5.5f;
	auto& bb = agent->get_blackboard();
	for (int i = 0; i < other.size(); i++) {
		if (other[i]->get_id() != agent->get_id()) {
			float dist = DirectX::SimpleMath::Vector3::Distance(agent->get_position(), other[i]->get_position());
			if (dist <= 2 * radius) {
				bb.set_value("Collided", true);
				on_success();
				break;
			}
			else {
				bb.set_value("Collided", false);

			}
		}
	}
	on_failure();
	//float distToPlayer = DirectX::SimpleMath::Vector3::Distance(agent->get_position() - agents.get()->get_all_agents_by_type("Player").back()->get_position());
	
	//bb.set_value("Distance To Player", distToPlayer);
	//bb.set_value("Current Scale", agent->get_scaling());
	display_leaf_text();

}