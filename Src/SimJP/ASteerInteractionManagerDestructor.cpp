// ASteerInteractionManager: destruction.
#include "ASteerInteractions.h"
#include "TNewDelete.h"

ASteerInteractionManager::~ASteerInteractionManager()
{
    m_oNodes.DeleteAll();
    m_oRoadPointNodes.DeleteAll();
}

bool ASteerInteractionManager::CheckForNewInteraction(ASteer* steer)
{
    if (m_unk18 > m_unk14)
    {
        return CheckForNewInteractionAux(m_oNodes, steer);
    }
    return false;
}

void ASteerInteractionManager::Update(float deltaTime)
{
    if (m_unk18 > m_unk14)
    {
        m_unk18 = 0.0f;
    }
    m_unk18 += deltaTime;
}
