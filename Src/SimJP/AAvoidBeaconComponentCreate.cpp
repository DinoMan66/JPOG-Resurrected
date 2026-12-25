// AAvoidBeaconComponent: the state after creating or loading.
#include "AAvoidBeaconComponent.h"
#include "AParticles.h"

void AAvoidBeaconComponent::PostDeserialiseLink()
{
    if (m_bAnimationPlaying)
    {
        PlayEmitAnimation();
    }
    else
    {
        StopEmitAnimation();
        AAvoidanceBeconParticles* particles = FindBeconParticles();
        if (particles)
        {
            particles->vf19();
        }
    }
}

void AAvoidBeaconComponent::OnPostCreate()
{
    StopEmitAnimation();
    AAvoidanceBeconParticles* particles = FindBeconParticles();
    if (particles)
    {
        particles->vf19();
    }
}
