#include <pch.h>
#include "L_Rave.h"
#include "Agent/BehaviorAgent.h"

void L_Rave::on_enter()
{
    timer = 180.f;
    
    hue = 0.f;
    BehaviorNode::on_leaf_enter();
}

void L_Rave::on_update(float dt)
{
    static float accumTest = 0.f;
    static float hueTest = 0.f;
    const auto keyState = InputHandler::get_current_state(KBKeys::ZERO);
    if (keyState == InputHandler::InputState::PRESSED) {
        set_status(NodeStatus::EXITING);
        for (int i = 0; i < 5; i++) {
            audioManager.get()->StopMusic(L"Assets\\Audio\\rave.wav");
        }
        on_failure();
    }
    std::cout << "accum time in rave: " << accumTest << std::endl;
    accumTest += dt;
    if (accumTest >= timer) {
        hueTest = 0.f;
        accumTest = 0.f;
        on_success();
    }
    hueTest += 20.f * dt;
    if (hueTest > 360.f) {
        hueTest = 0.f;
    }
    Vec3 RGB = agent->get_color();
    float x = (1 - fabs(fmod(hue / 60.0f, 2) - 1));

    Vec3 newRGB;

    if (hueTest < 60) {
        newRGB.x = 1.f;
        newRGB.y = x;
        newRGB.z = 0; 
    }
    else if (hueTest < 120) {
        newRGB.x = x; 
        newRGB.y = 1.f; 
        newRGB.z = 0; 
    }
    else if (hueTest < 180) {
        newRGB.x = 0; 
        newRGB.y = 1.f; 
        newRGB.z = x; 
    }
    else if (hueTest < 240) {
        newRGB.x = 0; 
        newRGB.y = x; 
        newRGB.z = 1.f;
    }
    else if (hueTest < 300) {
        newRGB.x = x; 
        newRGB.y = 0; 
        newRGB.z = 1.f; 
    }
    else { 
        newRGB.x = 1.f; 
        newRGB.y = 0; 
        newRGB.z = x; 
    }

    agent->set_color(newRGB);
    //agent->set_pitch(accum / timer);
    set_status(NodeStatus::READY);

    display_leaf_text();
}