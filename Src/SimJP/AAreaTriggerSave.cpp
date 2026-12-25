// AAreaTrigger: loading.
#include "AAreaTrigger.h"
#include "ASaveData.h"

bool AAreaTrigger::Serialise(ASaveData& data)
{
    ATrigger::Serialise(data);
    for (int i = 0; i < 4; i++)
    {
        data.PutValue("Point", m_oAreaTrigger.m_aLines[i].m_oStart);
    }
    data.PutValue("Visible", m_apParticles.Count() > 0);
    data.PutValue("Target", m_oTargetPos);
    return true;
}

bool AAreaTrigger::Deserialise(ASaveData& data)
{
    ATrigger::Deserialise(data);
    Toshi::TVector2 points[4];
    for (int i = 0; i < 4; i++)
    {
        data.GetValue("Point", points[i]);
    }
    m_oAreaTrigger.CreateBoundingBox(points);
    int version = data.GetClassVersionMajor(m_sClass);
    if (version >= 2)
    {
        bool visible;
        data.GetValue("Visible", visible);
        SetVisible(visible);
    }
    if (version >= 3)
    {
        data.GetValue("Target", m_oTargetPos);
    }
    else
    {
        SetTargetPosToCenterOfArea();
    }
    return true;
}
