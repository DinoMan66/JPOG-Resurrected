// ADiseaseManager: loading.
#include "ADiseaseManager.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnit.h"

bool ADiseaseManager::Serialise(ASaveData& data)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    int count = 0;
    for (Toshi::TNodeList<DiseasedUnit>::Iterator it = m_oDiseasedUnits.Begin(); it != Toshi::TNodeList<DiseasedUnit>::Iterator(m_oDiseasedUnits.End()); ++it)
    {
        bool removed = Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit == 0 ||
                       Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit->IsDying() == true;
        if (!removed)
        {
            bool save = Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit->IsSerialiseable() == true ? true : false;
            if (save)
            {
                count++;
            }
        }
    }
    data.PutValue("SickUnits", count);
    if (count > 0)
    {
        for (Toshi::TNodeList<DiseasedUnit>::Iterator it = m_oDiseasedUnits.Begin(); it != Toshi::TNodeList<DiseasedUnit>::Iterator(m_oDiseasedUnits.End()); ++it)
        {
            bool removed = Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit == 0 ||
                           Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit->IsDying() == true;
            if (!removed)
            {
                bool save = Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit)->m_pUnit->IsSerialiseable() == true ? true : false;
                if (save)
                {
                    proxy = Toshi::TManagedPtr<AUnitProxy>(it->m_oUnit);
                    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, proxy);
                }
            }
        }
    }
    data.PutValue("LastCheck", m_fLastCheck);
    int diseases = 7;
    data.PutValue("NumberOfDiseases", diseases);
    // the original writes the disease flag as the vaccine flag as well
    for (int i = 0; i < 7; i++)
    {
        data.PutValue("DiseaseFound", m_abDiseaseFound[i]);
        data.PutValue("VaccineFound", m_abDiseaseFound[i]);
    }
    data.PutValue("NumDiseasesFound", m_iNumDiseasesFound);
    data.PutValue("NumVaccinesFound", m_iNumVaccinesFound);
    return true;
}

bool ADiseaseManager::Deserialise(ASaveData& data)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    int count;
    data.GetValue("SickUnits", count);
    if (count > 0)
    {
        proxy = 0;
        for (int i = 0; i < count; i++)
        {
            AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, proxy);
            AUnit* unit = AUnit::GetUnitFromProxy(proxy);
            if (unit != 0)
            {
                AddDiseasedUnit(unit->GetUID());
            }
        }
    }
    data.GetValue("LastCheck", m_fLastCheck);
    int diseases;
    data.GetValue("NumberOfDiseases", diseases);
    // the original reads the vaccine flag into the disease flag as well
    for (int i = 0; i < 7; i++)
    {
        data.GetValue("DiseaseFound", m_abDiseaseFound[i]);
        data.GetValue("VaccineFound", m_abDiseaseFound[i]);
    }
    data.GetValue("NumDiseasesFound", m_iNumDiseasesFound);
    data.GetValue("NumVaccinesFound", m_iNumVaccinesFound);
    return true;
}
