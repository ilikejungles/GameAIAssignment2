#include <pch.h>
#include "D_ScrollUpCheck.h"

void D_ScrollUpCheck::on_enter() {
    BehaviorNode* child = children.front();
    child->set_status(NodeStatus::READY);
    BehaviorNode::on_enter();
    //set_status(child->get_status());
}

void D_ScrollUpCheck::on_update(float dt)
{
    //std::cout << "Checking down check" << std::endl;
    int check = agent->get_blackboard().get_value<int>("Scroll Change");
    if (check > 0.0f)
    {
        BehaviorNode* child = children.front();

        child->tick(dt);

        // assume same status as child
        on_success();
    }
    else {
        on_failure();
    }
}