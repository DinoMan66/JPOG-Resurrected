// AUnitArtifact: an object placed in the park to draw dinosaurs or visitors.
#include "AStationarySteer.h"
#include "AUnitArtifact.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AUnitArtifact)

bool AUnitArtifact::IsAtRest()
{
    return m_oDynamics.IsAtRest();
}

bool AUnitArtifact::IsSerialiseable()
{
    return true;
}

Toshi::TClass& AUnitArtifact::GetSteerClass() const
{
    return AStationarySteer::m_sClass;
}

void AUnitArtifact::SetVelocity(Toshi::TVector3 const& velocity)
{
    m_oDynamics.SetCurrentVelocity(velocity);
}

bool AUnitArtifact::Serialise(ASaveData& data)
{
    m_oDynamics.Serialise(data);
    return true;
}

bool AUnitArtifact::Deserialise(ASaveData& data)
{
    m_oDynamics.Deserialise(data);
    return true;
}
