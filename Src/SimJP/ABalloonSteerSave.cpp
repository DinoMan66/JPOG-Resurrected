// ABalloonSteer: saving and loading.
#include "ABalloonSteer.h"
#include "ASaveData.h"

bool ABalloonSteer::Serialise(ASaveData& data, AUnit& unit, int version)
{
    AHelicopterSteer::Serialise(data, unit, version);
    data.StartSubSection("ABalloonSteer");
    data.PutValue("HasArrived", m_bArrived);
    data.PutValue("Point1", m_oPoint1);
    data.PutValue("Point2", m_oPoint2);
    data.PutValue("SwayModifier", m_fSwayModifier);
    data.PutValue("ArrivalDist", m_fArrivalDist);
    data.EndSubSection("ABalloonSteer");
    return true;
}

bool ABalloonSteer::Deserialise(ASaveData& data, AUnit& unit, int version)
{
    AHelicopterSteer::Deserialise(data, unit, version);
    data.StartSubSection("ABalloonSteer");
    data.GetValue("HasArrived", m_bArrived);
    data.GetValue("Point1", m_oPoint1);
    data.GetValue("Point2", m_oPoint2);
    data.GetValue("SwayModifier", m_fSwayModifier);
    data.GetValue("ArrivalDist", m_fArrivalDist);
    data.EndSubSection("ABalloonSteer");
    return true;
}
