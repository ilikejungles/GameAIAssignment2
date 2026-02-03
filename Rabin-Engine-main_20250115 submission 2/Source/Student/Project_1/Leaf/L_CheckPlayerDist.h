#pragma once
#include "BehaviorNode.h"

class L_CheckPlayerDist : public BaseNode<L_CheckPlayerDist>
{
protected:
    virtual void on_update(float dt);
};
