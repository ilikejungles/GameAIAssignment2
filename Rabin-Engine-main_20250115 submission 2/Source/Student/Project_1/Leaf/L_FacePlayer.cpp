#include <pch.h>
#include "L_FacePlayer.h"
#include "Agent/BehaviorAgent.h"

void L_FacePlayer::on_enter()
{
    timer = 1.5f;
    accum = 0.f;
    targetPoint = agents.get()->get_all_agents_by_type("Player").back()->get_position();
    float dotProd = agent->get_forward_vector().Dot(targetPoint);
    oriAng = agent->get_pitch();
    ang = acosf(dotProd / (targetPoint.Length() * agent->get_forward_vector().Length()));
    ang *= (PI / 180);
    BehaviorNode::on_leaf_enter();
}

void L_FacePlayer::on_update(float dt)
{

    //float dotProd = DirectX::SimpleMath::Vector3::Dot(targetPoint, agent->get_forward_vector());
    
    if (accum >= timer)
    {
        on_success();
    }
    else {
        agent->set_pitch(oriAng + ang * (accum/timer));
        accum += dt;
        BehaviorNode::set_status(NodeStatus::RUNNING);
    }

    display_leaf_text();
}
