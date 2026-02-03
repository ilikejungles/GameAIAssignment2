#include <pch.h>
#include "L_Spin.h"
#include "Agent/BehaviorAgent.h"

void L_Spin::on_enter()
{
    timer = 10.f;
    accum = 0.f;
    BehaviorNode::on_leaf_enter();
}

void L_Spin::on_update(float dt)
{
    const auto keyState = InputHandler::get_current_state(KBKeys::ONE);
    if (keyState == InputHandler::InputState::PRESSED) {
        set_status(NodeStatus::EXITING);
        for (int i = 0; i < 5; i++) {
            audioManager.get()->StopMusic(L"Assets\\Audio\\helicopter.wav");
        }
        on_failure();
    }
    accum += dt;
    if (accum >= timer) {
        agent->get_blackboard().set_value("Replay Heli", 1);
        std::cout << "got out of spin" << std::endl;
        on_success();
    }
    float currYaw = agent->get_yaw();
    currYaw += 10.f * dt;
    agent->set_yaw(currYaw);
    set_status(NodeStatus::READY);

    display_leaf_text();
}