#include <pch.h>
#include "D_AlwaysSucceed.h"

void D_AlwaysSucceed::on_update(float dt)
{
    BehaviorNode* child = children.front();

    child->tick(dt);

    if (child->succeeded() == true)
    {
        on_success();
    }
    else if (child->failed() == true)
    {
        on_success();
    }

}