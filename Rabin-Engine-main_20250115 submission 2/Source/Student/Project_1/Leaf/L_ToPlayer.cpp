#include <pch.h>
#include "L_ToPlayer.h"
#include "Agent/BehaviorAgent.h"

void L_ToPlayer::on_enter()
{
    moveSpeedRun = 10.f;
    playerPos = agents.get()->get_all_agents_by_type("Player").back()->get_position();
    //std::cout << "In ToPlayer" << std::endl;
    BehaviorNode::on_leaf_enter();
}

void L_ToPlayer::on_update(float dt)
{
    //std::cout << "In ToPlayer" << std::endl;
    DirectX::SimpleMath::Vector3 currPos = agent->get_position();
    const auto keyState = InputHandler::get_key_triggered(KBKeys::C);
    auto& bb = agent->get_blackboard();

    std::vector<Agent*> other = agents.get()->get_all_agents();
    float radius = 2.5f;
    bool coll = false;
    //auto& bb = agent->get_blackboard();
    for (int i = 0; i < other.size(); i++) {
        if (other[i]->get_id() != agent->get_id()) {
            float dist = DirectX::SimpleMath::Vector3::Distance(agent->get_position(), other[i]->get_position());
            if (dist <= 2 * radius) {
                coll = true;
                break;
            }
            else {
                coll = false;
            }
        }
    }
    //std::cout << "In ToPlayer" << std::endl;
    const auto keyState2 = InputHandler::get_current_state(KBKeys::A);
    if (keyState == InputHandler::InputState::PRESSED) {
        std::cout << "C triggered once(To Player Node)" << std::endl;

        bb.set_value("A Pressed", 0);
        bb.set_value("C Pressed", 1);
        if (!coll) {
            agent->set_movement_speed(moveSpeedRun);
            bool result = agent->move_toward_point(playerPos, dt);
            if (result) {

                on_success();
            }
        }
        else {
            on_success();
        }
    }
    else if (keyState2 == InputHandler::InputState::PRESSED) {
        bb.set_value("A Pressed", 1);
        bb.set_value("C Pressed", 0);
        if (agent->get_type() == "Tsun Bird") {
            if (bb.get_value<int>("Played Hmph")) {
                bb.set_value("Played Hmph", 0);
            }
        }
        on_failure();
    }
    else {
        if (bb.get_value<int>("C Pressed") == 1) {
            on_success();
        }
        else {
            on_failure();
        }
    }

    

    display_leaf_text();
}