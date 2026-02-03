#include <pch.h>
#include "L_PlayOkay.h"

void L_PlayOkay::on_enter()
{
	audioManager->PlaySoundEffect(L"Assets\\Audio\\okay.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}