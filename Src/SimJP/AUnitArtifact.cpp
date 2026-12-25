// AUnitArtifact: an object placed in the park to draw dinosaurs or visitors.
#include "AStationarySteer.h"
#include "ASimJPTerrain.h"
#include "AParkManager.h"
#include "AParticles.h"
#include "AUnitArtifact.h"
#include "TNewDelete.h"

extern float g_8c5080;        // bounce factor of an artifact
extern float g_8c5084;        // friction
extern float g_8c5088;        // collision radius

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitArtifact)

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

void AUnitArtifact::InitialiseUnit(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    AUnit::InitialiseUnit(position, direction);
    m_oDynamics.SetCurrentPosition(position);
}

bool AUnitArtifact::OnCreate()
{
    AVisibleUnit::OnCreate();
    m_oDynamics.Initialise();
    float bounceFactor = g_8c5080;
    m_oDynamics.SetBounceFactor(bounceFactor);
    float friction = g_8c5084;
    m_oDynamics.SetFriction(friction);
    float collisionRadius = g_8c5088;
    m_oDynamics.SetCollisionRadius(collisionRadius);
    m_oDynamics.SetRollSpeedToVelocityRatio(0.08f);
    m_oDynamics.SetYawSpeedToVelocityRatio(0.08f);
    m_oDynamics.SetEuler(0.0f, 0.0f);
    m_oDynamics.TumbleEffect_EmitDust(true);
    m_oDynamics.UseIntegration_Euler();
    m_oDynamics.StartTumbleEffect(Toshi::TVector3(3.0f, 0.0f, 1.0f));
    return true;
}

void AUnitArtifact::RefreshObject()
{
    ADynamics& dynamics = m_oDynamics;
    if (m_oDynamics.m_bAtRest == true)
    {
        dynamics.SetCurrentVelocity(Toshi::TVector3(0.0f, 0.0f, 0.0f));
        Toshi::TVector3 position = m_oDynamics.m_oPosition;
        AParkManager::GetTerrain()->SafeGetHeight(position);
        dynamics.SetCurrentPosition(position);
        if (m_pParticles)
        {
            m_pParticles->SetPosition(position);
        }
    }
}
