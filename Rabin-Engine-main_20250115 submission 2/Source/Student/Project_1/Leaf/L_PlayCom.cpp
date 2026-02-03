#include <pch.h>
#include "L_PlayCom.h"

void L_PlayCom::on_enter()
{
	audioManager->PlaySoundEffect(L"Assets\\Audio\\compliance.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}