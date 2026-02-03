#include <pch.h>
#include "L_PlayRave.h"

void L_PlayRave::on_enter()
{
	audioManager->SetVolume(0.005f);
	audioManager->PlaySoundEffect(L"Assets\\Audio\\rave.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}