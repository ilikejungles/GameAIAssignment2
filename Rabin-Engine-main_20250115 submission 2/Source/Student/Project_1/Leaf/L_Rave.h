#pragma once
#include "BehaviorNode.h"

class L_Rave : public BaseNode<L_Rave>
{
private:
    float accum;
    float timer;
    float hue;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};