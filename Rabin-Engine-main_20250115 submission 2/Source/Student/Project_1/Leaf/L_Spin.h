#pragma once
#include "BehaviorNode.h"

class L_Spin : public BaseNode<L_Spin>
{
private:
    float accum;
    float timer;
protected:
    virtual void on_enter();
    virtual void on_update(float dt);
};