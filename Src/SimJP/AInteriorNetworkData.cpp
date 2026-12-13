// AInteriorNetworkData: the path data of one interior network.
#include "AInteriorNetworkData.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AInteriorNetworkData)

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
