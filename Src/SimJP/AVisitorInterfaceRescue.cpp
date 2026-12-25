// AVisitorInterface: leaving the road and being rescued.
#include "AVisitorInterface.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAttachmentObject.h"
#include "ACreatureSteer.h"
#include "AParkManager.h"
#include "ASteer.h"

void AVisitorInterface::SwitchToOffRoadSteering(bool wander)
{
    if (!m_pSteer->IsA(sm_rDinoSteerClass))
    {
        m_pSteer->Command_DisconnectFromRoadNetwork();
        if (sm_iDinoSteeringCount < sm_ciMaxDinoSteeringCount)
        {
            SwitchSteeringClass(sm_rDinoSteerClass);
            sm_iDinoSteeringCount++;
            if (wander)
            {
                m_pSteer->Command_WanderPathfindingSpecific();
            }
        }
    }
}

void AVisitorInterface::BreakWaitRescue(bool removeTarget)
{
    SetMovement(true);
    m_pAnimatableObject->ChangeMoveAnimationSet(0);
    if (m_pSteer->IsExactly(ACreatureSteer::m_sClass))
    {
        static_cast<ACreatureSteer*>(m_pSteer)->SetNoAvoidanceSteer(false);
    }
    if (removeTarget)
    {
        m_usFlags &= ~0x400;
        AParkManager::GetParkManager()->GetRangerControllerList()->RemoveServiceTarget(this);
    }
}

void AVisitorInterface::MakeEmergencyPanic()
{
    if (m_pAttachment->GetState() != 0)
    {
        m_pAttachment->Hide(0, true);
    }
    if (m_pSteer->GetCurrentSteerInteraction())
    {
        m_pSteer->CancelSteerInteraction();
    }
    SetToRunMode(static_cast<SetModeType>(1), GetAutoRunSpeedModifier());
}
