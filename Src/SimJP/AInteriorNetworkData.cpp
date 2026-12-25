// AInteriorNetworkData: the path data of one interior network.
#include "AInteriorNetworkData.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitBuilding.h"
#include "AInteriorPath.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AInteriorNetworkData)

int AInteriorNetworkData::GetNumPaths()
{
    return m_iNumPaths;
}

AInteriorPathData* AInteriorNetworkData::GetPathData(int path)
{
    return m_ppPathData[path];
}

int AInteriorNetworkData::GetNetworkNumber() const
{
    return m_iNetworkNumber;
}

AInteriorNetworkNames::NetworkTypes AInteriorNetworkData::GetNetworkType() const
{
    return m_eNetworkType;
}

// The data of the network is shared by all buildings of the unit type
void AInteriorNetwork::Create(AUnitBuilding& building, int network, const PProperties* properties)
{
    AUnitFactoryUnitType* unitType = building.GetTypeInfo();
    for (int i = 0; i < unitType->m_aUnitStaticData.m_count; i++)
    {
        AUnitStaticData* staticData = unitType->m_aUnitStaticData.m_data[i];
        if (staticData->IsExactly(AInteriorNetworkData::m_sClass) && static_cast<AInteriorNetworkData*>(staticData)->GetNetworkNumber() == network)
        {
            m_pData = static_cast<AInteriorNetworkData*>(staticData);
            break;
        }
    }
    if (!m_pData)
    {
        m_pData = new AInteriorNetworkData;
        m_pData->Create(building, network, properties);
        unitType->m_aUnitStaticData.Add(m_pData);
    }
    m_iNumPaths = m_pData->GetNumPaths();
    m_eNetworkType = m_pData->GetNetworkType();
    m_ppPaths = new AInteriorPath*[m_iNumPaths];
    for (int path = 0; path < m_iNumPaths; path++)
    {
        AInteriorPathData* pathData = m_pData->GetPathData(path);
        m_ppPaths[path] = static_cast<AInteriorPath*>(pathData->GetPathClass().CreateObject());
        m_ppPaths[path]->Create(building, pathData);
    }
}
