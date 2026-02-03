#include <pch.h>
#include "L_PlayHmph.h"

void L_PlayHmph::on_enter()
{
	auto& bb = agent->get_blackboard();
	bool res = bb.get_value<int>("Played Hmph");
	static bool playedBefore = false;
	if (res == 0) {
		audioManager->PlaySoundEffect(L"Assets\\Audio\\hmph.wav");
		BehaviorNode::on_leaf_enter();
		on_success();
		bb.set_value("Played Hmph", 1);
	}
	else {
		BehaviorNode::on_leaf_enter();
		on_success();
	}
}