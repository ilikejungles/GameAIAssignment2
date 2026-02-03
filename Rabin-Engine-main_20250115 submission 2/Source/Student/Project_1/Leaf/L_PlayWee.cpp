#include <pch.h>
#include "L_PlayWee.h"

void L_PlayWee::on_enter()
{
	audioManager->PlaySoundEffect(L"Assets\\Audio\\wee.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}