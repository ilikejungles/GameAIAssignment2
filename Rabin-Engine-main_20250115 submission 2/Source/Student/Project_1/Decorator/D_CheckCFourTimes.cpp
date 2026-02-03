#include <pch.h>
#include "D_CheckCFourTimes.h"


void D_CheckCFourTimes::on_enter()
{
    BehaviorNode* child = children.front();
    child->set_status(NodeStatus::READY);
    accum = 0.f;
    max = 10.f;
    BehaviorNode::on_enter();
}

void D_CheckCFourTimes::on_update(float dt)
{
    auto& bb = agent->get_blackboard();
    BehaviorNode* child = children.front();
    int currAmount = bb.get_value<int>("C Count");
    int follow = bb.get_value<int>("C Pressed");
    if (follow == 1) {
        on_success();
    }
    else {
        if (currAmount > 0 && currAmount % 4 == 0) {
            child->tick(dt);
            on_success();
        }
        else {
            on_failure();
        }
    }
   
}
