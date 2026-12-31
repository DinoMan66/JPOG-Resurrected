// AKinematicsObstructionArray: the obstructions around a unit.
#include "AKinematicsObstructionArray.h"
#include "AKinematicsObstructions.h"
#include "TMath.h"
#include "TNewDelete.h"

void AKinematicsObstructionArray::AffectUnit(const Toshi::TVector3& position, Toshi::TVector3& velocity, Toshi::TVector3& facing)
{
    int size = m_oObstructions.Count();
    for (int i = 0; i < size; i++)
    {
        m_oObstructions[i]->AffectUnit(position, velocity, facing);
    }
}

float AKinematicsObstructionArray::GetEarlyStopRadius(const Toshi::TVector3& position)
{
    float radius = 0.0f;
    int size = m_oObstructions.Count();
    for (int i = 0; i < size; i++)
    {
        float obstructionRadius = m_oObstructions[i]->GetEarlyStopRadius(position);
        radius = Toshi::TMath::Max(radius, obstructionRadius);
    }
    return radius;
}
