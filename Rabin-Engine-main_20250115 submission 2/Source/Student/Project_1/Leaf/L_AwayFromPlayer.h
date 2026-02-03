#pragma once
#include "BehaviorNode.h"

class L_AwayFromPlayer : public BaseNode<L_AwayFromPlayer>
{
private:
    DirectX::SimpleMath::Vector3 player;
    float moveSpeedRun;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};
