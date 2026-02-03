#pragma once
#include "BehaviorNode.h"

class L_CheckMouseScroll : public BaseNode<L_CheckMouseScroll>
{
protected:
    virtual void on_update(float dt);
};