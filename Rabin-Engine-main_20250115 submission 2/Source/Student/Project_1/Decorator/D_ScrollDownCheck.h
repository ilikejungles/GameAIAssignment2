#pragma once
#include "BehaviorNode.h"

class D_ScrollDownCheck : public BaseNode<D_ScrollDownCheck>
{
protected:
    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};