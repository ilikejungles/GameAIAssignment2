#include <pch.h>
#include "L_PlayAww.h"

void L_PlayAww::on_enter()
{
	audioManager->PlaySoundEffect(L"Assets\\Audio\\aww.wav");
	BehaviorNode::on_leaf_enter();
	on_success();
}