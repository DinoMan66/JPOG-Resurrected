// AUnitTerritory: construction and the decal that shows it.
#include "AUnitTerritory.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "AUnitNNPerception.h"
#include "TNewDelete.h"

AUnitTerritory::AUnitTerritory()
{
    m_oCentre.Set(0.0f, 0.0f, 0.0f);
    m_fRating = 0.0f;
    m_fRadius = 0.0f;
    m_fRadiusSq = 0.0f;
    m_unk34 = 1.0f;
    m_ucFlags = 0;
    m_oDecalCentre.Set(0.0f, 0.0f, 0.0f);
}

void AUnitTerritory::EnableDecal(bool enable)
{
    if (enable)
    {
        m_ucFlags |= 1;
    }
    else
    {
        AUnitManager::GetUnitManager()->RemoveTerritoryDecalUpdate(*this);
        m_oDecals.DeleteAll();
        m_ucFlags &= ~1;
    }
}

void AUnitTerritory::UpdateDecal()
{
    if (m_ucFlags & 1)
    {
        AUnitManager::GetUnitManager()->SetTerritoryDecalUpdate(*this, 0.9f);
    }
}

float AUnitTerritory::TerritoryFactorRatingFood(const Toshi::TVector3& position, float radius, const AUnit& unit)
{
    unit.GetNNPerception()->GetInputs();
    return 0.0f;
}
