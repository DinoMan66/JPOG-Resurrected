// AFlock: loading.
#include "AFlock.h"
#include "AFlockManager.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnit.h"

bool AFlock::Serialise(ASaveData& data)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    data.StartSubSection("FlockGroup");
    proxy = 0;
    int count = 0;
    for (Toshi::TNodeList<AFlockUnit>::Iterator it = m_oFlockUnits.Begin(); it != Toshi::TNodeList<AFlockUnit>::Iterator(m_oFlockUnits.End()); ++it)
    {
        if (it->GetProxy()->m_pUnit != 0 && it->GetProxy()->m_pUnit->IsDying() != true)
        {
            bool save = it->GetProxy()->m_pUnit->IsSerialiseable() == true ? true : false;
            if (save)
            {
                count++;
            }
        }
    }
    data.PutValue("NumUnits", count);
    if (count > 0)
    {
        unsigned int mode = m_eMode;
        data.PutValue("Mode", mode);
        data.PutValue("Cohesion", m_fCohesionRange);
        data.PutValue("Separation", m_fSeparationRange);
        data.PutValue("Radius", m_fFlockRadius);
        data.PutValue("MaxSize", m_iMaxFlockSize);
        data.PutValue("Centre", m_oCentreMass);
        data.PutValue("Alignment", m_oAlignmentDir);
        for (Toshi::TNodeList<AFlockUnit>::Iterator it = m_oFlockUnits.Begin(); it != Toshi::TNodeList<AFlockUnit>::Iterator(m_oFlockUnits.End()); ++it)
        {
            if (it->GetProxy()->m_pUnit != 0 && it->GetProxy()->m_pUnit->IsDying() != true)
            {
                bool save = it->GetProxy()->m_pUnit->IsSerialiseable() == true ? true : false;
                if (save)
                {
                    proxy = it->GetProxy();
                    AUnitManager::GetUnitManager()->SerialiseUnitProxy(data, proxy);
                }
            }
        }
    }
    data.EndSubSection("FlockGroup");
    return true;
}

bool AFlock::Deserialise(ASaveData& data)
{
    Toshi::TManagedPtr<AUnitProxy> proxy;
    AFlockManager* flockManager = AUnitManager::GetUnitManager()->GetFlockManager();
    data.StartSubSection("FlockGroup");
    int count;
    data.GetValue("NumUnits", count);
    if (count > 0)
    {
        unsigned int mode;
        data.GetValue("Mode", mode);
        m_eMode = static_cast<FLOCK_MODES>(mode);
        data.GetValue("Cohesion", m_fCohesionRange);
        data.GetValue("Separation", m_fSeparationRange);
        data.GetValue("Radius", m_fFlockRadius);
        data.GetValue("MaxSize", m_iMaxFlockSize);
        data.GetValue("Centre", m_oCentreMass);
        data.GetValue("Alignment", m_oAlignmentDir);
        proxy = 0;
        for (int i = 0; i < count; i++)
        {
            AUnitManager::GetUnitManager()->DeserialiseUnitProxy(data, proxy);
            AUnit* unit = AUnit::GetUnitFromProxy(proxy);
            if (unit != 0)
            {
                unit->SetFlock(this);
                flockManager->JoinFlock(this, unit->GetUID());
                if (i == 0)
                {
                    SetAlpha(unit->GetUID());
                }
            }
        }
    }
    data.EndSubSection("FlockGroup");
    return true;
}
