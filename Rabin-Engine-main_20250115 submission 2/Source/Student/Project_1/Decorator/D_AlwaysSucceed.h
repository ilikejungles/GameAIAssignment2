#pragma once
#include "BehaviorNode.h"

class D_AlwaysSucceed : public BaseNode<D_AlwaysSucceed>
{
protected:
    virtual void on_update(float dt) override;
};