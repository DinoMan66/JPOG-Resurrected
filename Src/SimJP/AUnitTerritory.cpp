// AUnitTerritory: the ground a dinosaur regards as its own.
#include "AUnitTerritory.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitTerritory)

Toshi::TNodeList<ATerritoryDecal>& AUnitTerritory::GetDecalsList()
{
    return m_oDecals;
}

const float AUnitTerritory::GetTerritoryRadiusSq()
{
    return m_fRadiusSq;
}

const float AUnitTerritory::GetTerritoryRadius()
{
    return m_fRadius;
}

const Toshi::TVector3& AUnitTerritory::GetTerritoryCentre()
{
    return m_oCentre;
}

int AUnitTerritory::GetNumFactors()
{
    return m_iNumFactors;
}

bool AUnitTerritory::AddTerritoryFactor(const Toshi::TCString& name, const Toshi::TVector3* position, const AUnit* source, const AUnit& unit)
{
    return false;
}

float AUnitTerritory::TerritoryFactorRatingSocial(const Toshi::TVector3& position, float radius, const AUnit& unit)
{
    return 0.0f;
}
