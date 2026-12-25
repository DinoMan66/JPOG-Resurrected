// ARoadAddonInteraction: the steering interaction with a road add-on.
#include "ARoadAddonInteraction.h"
#include "TNewDelete.h"
#include "ASteer.h"
#include "ASteerInteractions.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadAddonInteraction)

bool ARoadAddonInteraction::IsFinished(ASteer* steer)
{
    return m_iState == 2;
}

void ARoadAddonInteraction::CancelInteraction(ASteer* steer)
{
    if (m_iState == 1)
    {
        AActiveUnit* unit = static_cast<AActiveUnit*>(steer->m_pUnitProxy->m_pUnit);
        steer->GetSteerKinematics();
        unit->m_pAnimatableObject->SetAutoBlend(true);
    }
    m_iState = 2;
    ASteerInteraction::CancelInteraction(steer);
}

void ARoadAddonInteraction::Update(float deltaTime, ASteer* steer)
{
    AActiveUnit* unit = static_cast<AActiveUnit*>(steer->m_pUnitProxy->m_pUnit);
    ASteerKinematics* kinematics = steer->GetSteerKinematics();
    AAnimatableObject* animatableObject = unit->m_pAnimatableObject;
    switch (m_iState)
    {
    case 0:
        if (!kinematics->IsSeekingConstant())
        {
            m_iState = 1;
            kinematics->SetSpeed(0.0f);
            kinematics->SetPosition(m_oPosition);
            kinematics->SetFacing(m_oFacing);
            animatableObject->SetAutoBlend(false);
            animatableObject->PlayAnim(m_oAnimation, m_bLoop, false);
        }
        break;
    case 1:
        if (!animatableObject->IsAnimStatePlaying(m_oAnimation))
        {
            m_iState = 2;
            animatableObject->SetAutoBlend(true);
        }
        break;
    case 2:
        break;
    }
}

ARoadAddonInteraction::~ARoadAddonInteraction()
{
}
