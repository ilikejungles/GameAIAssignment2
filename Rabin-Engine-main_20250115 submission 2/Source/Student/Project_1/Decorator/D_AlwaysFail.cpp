#include <pch.h>
#include "D_AlwaysFail.h"

void D_AlwaysFail::on_enter() {
    BehaviorNode* child = children.front();
    child->set_status(NodeStatus::READY);
    BehaviorNode::on_enter();
    //set_status(child->get_status());
}

void D_AlwaysFail::on_update(float dt)
{
    BehaviorNode* child = children.front();

    child->tick(dt);
    //std::cout << "child on update called" << std::endl;
    if (child->succeeded() == true)
    {
        on_failure();
    }
    else if (child->failed() == true)
    {
        on_failure();
    }

}