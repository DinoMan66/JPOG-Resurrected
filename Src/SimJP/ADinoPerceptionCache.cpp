// ADinoPerception: the functions that work on the cache of noticed units.
#include "ADinoPerception.h"
#include "AVisitorInterface.h"
#include "ASaveData.h"
#include "AUnitManager.h"
#include "AUnit.h"
#include "AApplication.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ADinoPerception::ADinoPerception()
    : m_oWaterPosition(Toshi::TVector3::VEC_ZERO), m_unk484(5.0f)
{
    m_oLure.Reset();
    m_oWater.Reset();
    m_oLure.m_fMag = 1.0f;
}

ADinoPerception::~ADinoPerception()
{
}

int ADinoPerception::GetAvailabilityCount(AvailabilityType type)
{
    int list;
    switch (type)
    {
        case 0:
            list = 2;
            break;
        case 1:
            list = 0;
            break;
        case 2:
            list = 1;
            break;
        case 3:
            list = 2;
            break;
        case 4:
            list = 2;
            break;
        case 5:
            list = 4;
            break;
        case 6:
            list = 3;
            break;
        default:
            return 0;
    }
    return m_oUnitCache.f66b100(list);
}

void ADinoPerception::AddUnitToPerception(const AUnit& unit, const AUnit& other, bool visible)
{
    bool detected = true;
    if (m_oUnitCache.f66a6f0(unit, other))
    {
        if (visible)
        {
            detected = IsDetectable(unit, other);
        }
        if (detected)
        {
            m_oUnitCache.f66a530(unit, other, g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent(), 1000000.0f, 0);
        }
    }
}

bool ADinoPerception::Serialise(ASaveData& data)
{
    data.StartSubSection("Perception");
    data.PutValue("TimeAdj", g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent());
    data.PutValue("ID", m_oLure.m_uiUID);
    data.PutValue("DistSq", m_oLure.m_fRating);
    data.PutValue("Type", static_cast<unsigned int>(m_oLure.m_iType));
    data.PutValue("Mag", m_oLure.m_fMag);
    data.PutValue("Time", m_oLure.m_fTime);
    data.PutValue("Invalidate", m_oLure.m_fInvalidate);
    data.PutValue("WaterPos", m_oWaterPosition);
    m_oUnitCache.f66aae0(data);
    data.EndSubSection("Perception");
    return true;
}

const ADinoPerception::APUnitAnalysisCacheData* ADinoPerception::GetHighestUnit(AvailabilityType type, const AUnit& unit, UnitFilter filter, const Toshi::TVector3* offset)
{
    int list;
    switch (type)
    {
        case 0:
            list = 2;
            break;
        case 1:
            list = 0;
            break;
        case 2:
            return GetClosestWater(unit, filter, 0);
        case 3:
            list = 2;
            break;
        case 4:
            list = 2;
            break;
        case 5:
            list = 4;
            break;
        case 6:
            list = 3;
            break;
        case 10:
            return GetClosestLure(unit, filter);
        default:
            return 0;
    }
    if (offset)
    {
        return m_oUnitCache.f669eb0(list, unit, filter, offset);
    }
    return m_oUnitCache.f669c10(list, unit, filter);
}

void ADinoPerception::PrintDebugData()
{
    m_oUnitCache.f66b0f0();
}

float ADinoPerception::GetSpeciesCrowding(const AUnit& unit)
{
    return m_oUnitCache.f66a810(unit);
}

int ADinoPerception::GetUnitCount(const AUnit& unit, UnitFilter filter)
{
    return m_oUnitCache.f66a750(unit, filter);
}

bool ADinoPerception::Deserialise(ASaveData& data)
{
    data.StartSubSection("Perception");
    float savedTime;
    data.GetValue("TimeAdj", savedTime);
    data.GetValue("ID", m_oLure.m_uiUID);
    data.GetValue("DistSq", m_oLure.m_fRating);
    unsigned int type;
    data.GetValue("Type", type);
    m_oLure.m_iType = type;
    data.GetValue("Mag", m_oLure.m_fMag);
    data.GetValue("Time", m_oLure.m_fTime);
    data.GetValue("Invalidate", m_oLure.m_fInvalidate);
    data.GetValue("WaterPos", m_oWaterPosition);
    m_oLure.m_fTime = g_oTheApp.GetKernel()->GetSystemTimer()->GetCurrent() - (savedTime - m_oLure.m_fTime);
    m_oUnitCache.f66ad80(data);
    data.EndSubSection("Perception");
    return true;
}

// The units on the list are noticed by one dinosaur less
void __stdcall ADinoPerception::DeactivateUnitCache(const Toshi::TNodeList<APUnitAnalysisCacheData>& cache)
{
    AUnitManager* manager = AUnitManager::GetUnitManager();
    Toshi::TManagedPtr<AUnitProxy> proxy;
    for (Toshi::TNodeList<APUnitAnalysisCacheData>::Iterator it = cache.Begin(); it != cache.End(); ++it)
    {
        if (it->m_bActive)
        {
            it->m_bActive = false;
            manager->UnitRetrieveByUID(it->m_uiUID, proxy);
            AUnit* unit = AUnit::GetUnitFromProxy(proxy);
            if (unit != 0 && (unit->GetUnitFlags() & AUnit::UNITFLAG_DYING) == 0)
            {
                AVisitorInterface* visitor = static_cast<AVisitorInterface*>(unit);
                visitor->DecrementDinoInterest();
            }
        }
    }
}
