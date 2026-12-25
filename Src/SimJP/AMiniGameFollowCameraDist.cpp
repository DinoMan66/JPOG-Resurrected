// AMiniGameFollowCamera (SimJP.exe): extra follow distance.
#include "AMiniGameFollowCamera.h"
#include "AParkManager.h"
#include "AUnit.h"
#include "AUnitSelection.h"

void AMiniGameFollowCamera::SetExtraDist(float extraDist)
{
    m_fExtraDist = extraDist;
}

void AMiniGameFollowCamera::ClearInterpolateFlag()
{
    SetFlag(static_cast<FLAGS>(0), false);
    AUnit* unit = AParkManager::GetUnitSelection()->GetSelectedUnit();
    if (unit)
    {
        m_uiUnitUID = unit->GetUID();
    }
}
