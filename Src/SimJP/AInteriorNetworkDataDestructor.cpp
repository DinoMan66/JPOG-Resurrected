// AInteriorNetworkData: deleting the path data.
#include "AInteriorNetworkData.h"
#include "AInteriorPath.h"
#include "TNewDelete.h"

AInteriorNetworkData::~AInteriorNetworkData()
{
    for (int i = 0; i < m_iNumPaths; i++)
    {
        if (m_ppPathData[i])
        {
            delete m_ppPathData[i];
        }
    }
    delete[] m_ppPathData;
}
