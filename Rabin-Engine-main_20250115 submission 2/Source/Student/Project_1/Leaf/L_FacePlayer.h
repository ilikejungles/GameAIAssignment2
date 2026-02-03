#pragma once
#include "BehaviorNode.h"

class L_FacePlayer : public BaseNode<L_FacePlayer>
{
protected:
    virtual void on_enter() override;
    virtual void on_update(float dt);
private:
    Vec3 targetPoint;
    float timer;
    float accum;
    float oriAng;
    float ang;
};