#pragma once
#include "BehaviorNode.h"

class L_ScaleUp : public BaseNode<L_ScaleUp>
{
private:
    Vec3 scale;
    int scrollChange;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};