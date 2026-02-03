#include <pch.h>
#include "D_ScrollDownCheck.h"

void D_ScrollDownCheck::on_enter() {
    BehaviorNode* child = children.front();
    child->set_status(NodeStatus::READY);
    BehaviorNode::on_enter();
    //set_status(child->get_status());
}

void D_ScrollDownCheck::on_update(float dt)
{
    int check = agent->get_blackboard().get_value<int>("Scroll Change");
    if (check < 0.0f)
    {
        BehaviorNode* child = children.front();

        child->tick(dt);

        on_success();
    }
    else {
        on_failure();
    }
}