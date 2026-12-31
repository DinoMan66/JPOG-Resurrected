// AUnitTerritory: saving and loading.
#include "AUnitTerritory.h"
#include "ASaveData.h"
#include "TNewDelete.h"

bool AUnitTerritory::Serialise(ASaveData& data)
{
    data.StartSubSection("Territory");
    data.PutValue("Pos", m_oCentre);
    data.PutValue("Radius", m_fRadius);
    data.PutValue("Rating", m_fRating);
    data.PutValue("LastPos", m_oDecalCentre);
    data.PutValue("NumFactors", m_oFactors.Count());
    for (Toshi::TNodeList<ATerritoryFactor>::Iterator it = m_oFactors.Begin(); it != Toshi::TNodeList<ATerritoryFactor>::Iterator(m_oFactors.End()); ++it)
    {
        data.PutValue("Type", static_cast<unsigned int>(it->m_eFactor));
        data.PutValue("Pos", it->m_oPosition);
        data.PutValue("Radius", it->m_fWeight);
        data.PutValue("Rating", it->m_fRating);
    }
    data.EndSubSection("Territory");
    return true;
}

