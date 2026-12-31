// ARoadPairInteractionNode: looks for a second visitor.
#include "ASteerInteractions.h"
#include "ARoadPairInteraction.h"
#include "ARoadPoint.h"
#include "ARoadSegment.h"
#include "ASteer.h"
#include "AUnitManager.h"
#include "AVisitorInterface.h"
#include "TNewDelete.h"

// The partner is a visitor of the same type and mood who walks towards this one on the same road segment
ASteerInteraction* ARoadPairInteractionNode::CheckForNewInteraction(ASteer* steer)
{
    if (ShouldCreateNewInteraction(steer))
    {
        AVisitorInterface* visitor = static_cast<AVisitorInterface*>(&steer->GetParentUnit());
        int experienceType = visitor->GetVisitorTypeInfo().m_eExperienceType;
        AnimType animType = GetVisitorAnimType(visitor);
        if (animType != ANIM_NONE)
        {
            const ARoadSegment* segment = steer->GetCurrentRoadSegment();
            const ARoadPoint* roadPoint = steer->GetCurrentRoadPoint();
            AUnit* partner = 0;
            Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
            if (segment != 0 && segment->GetUserCount() >= 2)
            {
                for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != units.End(); ++it)
                {
                    if (!it->IsDying() && it->IsVisitor() == true && !it->IsUnitDead() && visitor != it.Get())
                    {
                        ASteer& otherSteer = it->GetSteer();
                        if (segment == otherSteer.GetCurrentRoadSegment() && roadPoint != otherSteer.GetCurrentRoadPoint()
                            && animType == GetVisitorAnimType(static_cast<AVisitorInterface*>(it.Get()))
                            && experienceType == static_cast<AVisitorInterface*>(it.Get())->GetVisitorTypeInfo().m_eExperienceType
                            && static_cast<AVisitorInterface*>(it.Get())->m_cState == 0 && otherSteer.DoesSupportSteerInteraction() == true
                            && otherSteer.GetCurrentSteerInteraction() == 0)
                        {
                            partner = it.Get();
                            break;
                        }
                    }
                }
                if (partner != 0)
                {
                    HaveCreatedNewInteraction();
                    ASteer* partnerSteer = &partner->GetSteer();
                    ARoadPairInteraction* interaction = new ARoadPairInteraction(this, steer, partnerSteer);
                    if (!interaction->Create(steer, partnerSteer, m_aoFirstAnimations[animType], m_aoSecondAnimations[animType]))
                    {
                        delete interaction;
                        interaction = 0;
                    }
                    return interaction;
                }
            }
        }
    }
    return 0;
}
