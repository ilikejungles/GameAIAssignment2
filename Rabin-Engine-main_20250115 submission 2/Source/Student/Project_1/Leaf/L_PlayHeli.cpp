#include <pch.h>
#include "L_PlayHeli.h"

void L_PlayHeli::on_enter()
{

	audioManager->SetVolume(0.1f);
	audioManager->PlaySoundEffect(L"Assets\\Audio\\helicopter.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}