#include "BehaviorNode.h"

class L_CheckCollision : public BaseNode<L_CheckCollision>
{
protected:
    virtual void on_update(float dt);
};