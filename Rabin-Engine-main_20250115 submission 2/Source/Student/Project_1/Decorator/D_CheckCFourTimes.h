#pragma once
#include "BehaviorNode.h"

class D_CheckCFourTimes : public BaseNode<D_CheckCFourTimes>
{

protected:
    float accum;
    float max;

    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};