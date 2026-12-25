// AFlock: loading.
#include "AFlock.h"
#include "AFlockManager.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnit.h"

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
