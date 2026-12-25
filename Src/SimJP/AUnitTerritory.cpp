// AUnitTerritory: the ground a dinosaur regards as its own.
#include "AUnitTerritory.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitTerritory)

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
    return m_oFactors.Count();
}

bool AUnitTerritory::AddTerritoryFactor(const Toshi::TCString& name, const Toshi::TVector3* position, const AUnit* source, const AUnit& unit)
{
    return false;
}

float AUnitTerritory::TerritoryFactorRatingSocial(const Toshi::TVector3& position, float radius, const AUnit& unit)
{
    return 0.0f;
}

AUnitTerritory::ATerritoryFactor* AUnitTerritory::GetTerritoryFactor(TERRITORY_FACTORS factor)
{
    Toshi::TNodeList<ATerritoryFactor>::Iterator it(m_oFactors.Begin());
    Toshi::TNodeList<ATerritoryFactor>::Iterator end(m_oFactors.End());
    while (it != end)
    {
        if (it->m_eFactor == factor)
        {
            return it.Get();
        }
        ++it;
    }
    return 0;
}

void AUnitTerritory::InsertFactorSorted(ATerritoryFactor* factor)
{
    Toshi::TNodeList<ATerritoryFactor>::Iterator it(m_oFactors.Begin());
    Toshi::TNodeList<ATerritoryFactor>::Iterator end(m_oFactors.End());
    while (it != end)
    {
        // keep the list sorted, highest rating first
        if (it->m_fRating < factor->m_fRating)
        {
            m_oFactors.InsertBefore(it.Get(), factor);
            return;
        }
        ++it;
    }
    m_oFactors.InsertTail(factor);
}
