#include <pch.h>
#include "L_AwayFromPlayer.h"
#include "Agent/BehaviorAgent.h"

void L_AwayFromPlayer::on_enter()
{
    moveSpeedRun = 10.f;
    player = agents.get()->get_all_agents_by_type("Player").back()->get_position();
    BehaviorNode::on_leaf_enter();
}

void L_AwayFromPlayer::on_update(float dt)
{
    const auto keyState = InputHandler::get_current_state(KBKeys::A);
    std::vector<Agent*> other = agents.get()->get_all_agents();
    bool coll = false;
    auto& bb = agent->get_blackboard();

    if (keyState == InputHandler::InputState::PRESSED) {
        bb.set_value("C Pressed", 0);
        bb.set_value("A Pressed", 1);
        //std::cout << "A check succeed" << std::endl;
        on_success();
    }
    else {
        if (bb.get_value<int>("A Pressed") == 1) {
            //std::cout << "A check succeed and c unpressed" << std::endl;
            on_success();
        }
        else {
            on_failure();
        }
        
    }

    

    display_leaf_text();
}