#pragma once
#include "BehaviorNode.h"

class L_ToPlayer : public BaseNode<L_ToPlayer>
{
private:
    DirectX::SimpleMath::Vector3 playerPos;
    float moveSpeedRun;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};
