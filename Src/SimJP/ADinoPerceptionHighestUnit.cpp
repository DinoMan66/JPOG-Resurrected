// ADinoPerception: the best-rated unit of one kind, as a unit number.
#include "ADinoPerception.h"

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
