#pragma once
#include "BehaviorNode.h"

class D_ScrollUpCheck : public BaseNode<D_ScrollUpCheck>
{
protected:
    virtual void on_enter() override;
    virtual void on_update(float dt) override;
};