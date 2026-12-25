// AInteriorNetwork: saving and loading.
#include "AUnitBuilding.h"
#include "AInteriorPath.h"
#include "ASaveData.h"

bool AInteriorNetwork::Serialise(ASaveData& data)
{
    for (int i = 0; i < m_iNumPaths; i++)
    {
        data.StartSubSection("InteriorPath");
        m_ppPaths[i]->Serialise(data);
        data.EndSubSection("InteriorPath");
    }
    return true;
}

bool AInteriorNetwork::Deserialise(ASaveData& data)
{
    for (int i = 0; i < m_iNumPaths; i++)
    {
        data.StartSubSection("InteriorPath");
        m_ppPaths[i]->Deserialise(data);
        data.EndSubSection("InteriorPath");
    }
    return true;
}
