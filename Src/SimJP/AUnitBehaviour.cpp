// AUnitBehaviour: the behaviour a unit is running.
#include "AUnitBehaviour.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitBehaviour)

unsigned int AUnitBehaviour::GetPrevBehaviour() const
{
    return m_uiPrevBehaviour;
}

AParams& AUnitBehaviour::GetPassedParams()
{
    return m_oPassedParams;
}

bool AUnitBehaviour::IsCallStackEmpty()
{
    return m_iCallStackDepth == 0;
}

void AUnitBehaviour::ClearLookFSM()
{
    m_iLookFSM = 0;
}
