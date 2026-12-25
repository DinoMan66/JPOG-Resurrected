// AKinematicsObstructionArray: the obstructions around a unit.
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "TMath.h"
#include "TMemory.h"
#include "TNewDelete.h"

AKinematicsObstructionArray& AKinematicsObstructionArray::operator=(const AKinematicsObstructionArray& other)
{
    if (m_ppObstructions)
    {
        tfree(m_ppObstructions);
    }
    m_iSize = other.m_iSize;
    m_unk00 = other.m_unk00;
    m_unk08 = other.m_iSize;
    m_ppObstructions = static_cast<AKinematicsObstruction**>(tmalloc(m_unk08 * sizeof(AKinematicsObstruction*), 0, -1));
    for (int i = 0; i < m_iSize; i++)
    {
        m_ppObstructions[i] = other.m_ppObstructions[i];
    }
    return *this;
}

AKinematicsObstructionArray::AKinematicsObstructionArray(const AKinematicsObstructionArray& other)
{
    m_ppObstructions = 0;
    m_iSize = other.m_iSize;
    m_unk00 = other.m_unk00;
    m_unk08 = other.m_iSize;
    m_ppObstructions = static_cast<AKinematicsObstruction**>(tmalloc(m_unk08 * sizeof(AKinematicsObstruction*), 0, -1));
    for (int i = 0; i < m_iSize; i++)
    {
        m_ppObstructions[i] = other.m_ppObstructions[i];
    }
}

void AKinematicsObstructionArray::AffectUnit(const Toshi::TVector3& position, Toshi::TVector3& velocity, Toshi::TVector3& facing)
{
    int size = m_iSize;
    for (int i = 0; i < size; i++)
    {
        m_ppObstructions[i]->AffectUnit(position, velocity, facing);
    }
}

float AKinematicsObstructionArray::GetEarlyStopRadius(const Toshi::TVector3& position)
{
    float radius = 0.0f;
    int size = m_iSize;
    for (int i = 0; i < size; i++)
    {
        float obstructionRadius = m_ppObstructions[i]->GetEarlyStopRadius(position);
        radius = Toshi::TMath::Max(radius, obstructionRadius);
    }
    return radius;
}
