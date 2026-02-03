#include <pch.h>
#include "L_CheckPlayerDist.h"
#include "../Agent/BehaviorAgent.h"


void L_CheckPlayerDist::on_update(float dt) {
	float distToPlayer = DirectX::SimpleMath::Vector3::Distance(agent->get_position(), agents.get()->get_all_agents_by_type("Player").back()->get_position());
	auto& bb = agent->get_blackboard();
	bb.set_value("Distance To Player", distToPlayer);
	//bb.set_value("Current Scale", agent->get_scaling());
	on_success();

}