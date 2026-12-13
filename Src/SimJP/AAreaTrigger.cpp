// AAreaTrigger: a trigger that fires when something enters an area.
#include "AAreaTrigger.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAreaTrigger)

ACollider2D& AAreaTrigger::GetAreaTrigger()
{
    return m_oAreaTrigger;
}

bool AAreaTrigger::IsConditionMet(float deltaTime)
{
    return false;
}

bool AAreaTrigger::IsVisible() const
{
    return m_iVisibility > 0;
}

const Toshi::TVector2& AAreaTrigger::GetTriggerPosition(const int& index)
{
    return m_oAreaTrigger.m_aPoints[index].m_oPosition;
}

const Toshi::TVector2& AAreaTrigger::GetTargetPos() const
{
    return m_oTargetPos;
}

void AAreaTrigger::SetTargetPos(const Toshi::TVector2& position)
{
    m_oTargetPos = position;
}
