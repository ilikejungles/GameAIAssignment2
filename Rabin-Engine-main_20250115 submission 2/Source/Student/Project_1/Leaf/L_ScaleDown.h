#pragma once
#include "BehaviorNode.h"

class L_ScaleDown : public BaseNode<L_ScaleDown>
{
private:
    Vec3 scale;
    int scrollChange;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};