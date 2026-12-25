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

Toshi::TObject* __stdcall AInteriorNetwork::CreateObjectInPlace(void* memory)
{
    return new (memory) AInteriorNetwork;
}

Toshi::TObject* __stdcall AInteriorNetwork::CreateObject()
{
    return new AInteriorNetwork;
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

void AInteriorNetwork::SetNetworkName(const char* name)
{
    m_eNetworkType = f622c20(name);
}

void AInteriorNetwork::CreatePathArray(int count)
{
    m_iNumPaths = count;
    m_ppPaths = new AInteriorPath*[count];
    for (int i = 0; i < m_iNumPaths; i++)
    {
        m_ppPaths[i] = 0;
    }
}
