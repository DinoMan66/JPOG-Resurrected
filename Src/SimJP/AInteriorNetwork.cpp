// AInteriorNetwork
#include "AUnitBuilding.h"
#include "TNewDelete.h"

AInteriorPath* AInteriorNetwork::GetPath(int index)
{
    return m_ppPaths[index];
}

void __stdcall AInteriorNetwork::DeinitialiseStatic()
{
}

void __stdcall AInteriorNetwork::InitialiseStatic()
{
}

Toshi::TClass& AInteriorNetwork::GetClass() const
{
    return m_sClass;
}

AInteriorNetworkNames::NetworkTypes AInteriorNetwork::GetNetworkType() const
{
    return m_eNetworkType;
}

Toshi::TObject* __stdcall AInteriorNetwork::CreateObjectInPlace(void* memory)
{
    return new (memory) AInteriorNetwork;
}

int AInteriorNetwork::FindPathIndex(AInteriorPath* path)
{
    for (int i = 0; i < m_iNumPaths; i++)
    {
        if (m_ppPaths[i] == path)
            return i;
    }
    return -1;
}
