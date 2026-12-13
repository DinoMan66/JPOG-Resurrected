// AEnclosureAnalyser: saving.
#include "AEnclosureAnalyser.h"
#include "ASaveData.h"

extern AUnitManager* g_84c3e0;

bool AEnclosureAnalyser::Serialise(ASaveData& data)
{
    m_oQualities.Serialise(data);
    data.PutValue("PerceptionRadius", m_fPerceptionRadius);
    for (int i = 0; i < 4; i++) {
        int classCount = m_aucClassCounts[i];
        data.PutValue("ClassIndividualCount", classCount);
    }
    data.PutValue("PerceptionRefreshTime", m_fPerceptionRefreshTime);
    data.PutValue("LocalTerrainScore", m_fLocalTerrainScore);
    data.PutValue("m_fMinQualityValue", m_fMinQualityValue);
    g_84c3e0->SerialiseUnitProxy(data, reinterpret_cast<Toshi::TManagedPtr<AUnitProxy>&>(m_pOwnerProxy));
    data.PutValue("DinoEraCount", m_aiDinoEraCounts, 2);
    data.PutValue("PerceptionDirection", m_oPerceptionDirection);
    data.PutValue("NameModifier", m_iNameModifier);
    data.PutValue("Flags", m_ucFlags);
    return true;
}
