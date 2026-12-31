// ADinoPerception: the best-rated unit of one kind, as a unit number.
#include "ADinoPerception.h"
#include "ASteer.h"
#include "AUnitManager.h"

unsigned int ADinoPerception::GetHighestUnitUID(APerception::AvailabilityType type, const AUnit& unit, bool (__stdcall *filter)(const AUnit&, const AUnit&, const AUnit*, bool&))
{
    const APUnitAnalysisCacheData* data = GetHighestUnit(type, unit, filter, 0);
    if (data)
        return data->m_uiUID;
    return 0;
}

unsigned int ADinoPerception::GetHighestUnitUID(APerception::AvailabilityType type, const AUnit& unit)
{
    const APUnitAnalysisCacheData* data = GetHighestUnit(type, unit, DefaultCmpFn, 0);
    if (data)
        return data->m_uiUID;
    return 0;
}

unsigned int ADinoPerception::GetHighestUnitUID_PosOffset(APerception::AvailabilityType type, const AUnit& unit, const Toshi::TVector3& offset)
{
    const APUnitAnalysisCacheData* data = GetHighestUnit(type, unit, DefaultCmpFn, 0);
    if (data)
        return data->m_uiUID;
    return 0;
}

bool ADinoPerception::GetHighestAvailabilityPos(AvailabilityType type, const AUnit& unit, Toshi::TVector3& position)
{
    const APUnitAnalysisCacheData* data = GetHighestUnit(type, unit, DefaultCmpFn, 0);
    if (data)
    {
        if (type == 2)
        {
            position = m_oWaterPosition;
            return true;
        }
        AUnit* highest = AUnit::m_pUnitManager->UnitRetrieveByUID_TempPtr(data->m_uiUID);
        if (highest)
        {
            position = highest->GetSteer().GetPosition();
            return true;
        }
    }
    return false;
}

bool ADinoPerception::GetClosestWaterHeight(const AUnit& unit, Toshi::TVector3& position, float range)
{
    if (GetClosestWater(unit, DefaultCmpFn, &range))
    {
        position = m_oWaterPosition;
        return true;
    }
    return false;
}

unsigned int ADinoPerception::GetHighestUnitUID(const AUnit& unit, bool (__stdcall *filter)(const AUnit&, const AUnit&, const AUnit*, bool&))
{
    const APUnitAnalysisCacheData* data = m_oUnitCache.f66a0e0(unit, filter);
    if (data)
        return data->m_uiUID;
    return 0;
}
