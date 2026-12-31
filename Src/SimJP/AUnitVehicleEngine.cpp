// AUnitVehicle: its engine, sounds and explosion.
#include "ASafariSteer.h"
#include "AUnitVehicle.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "ARootStateController.h"
#include "ADefaultState.h"
#include "AMiniSafariState.h"
#include "AMissionController.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ASoundManager.h"
#include "TMath.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

float AUnitVehicle::AngleBetweenVectors(Toshi::TVector3 a, Toshi::TVector3 b)
{
    a.Normalise();
    b.Normalise();
    return Toshi::TMath::ACos(Toshi::TVector3::DotProduct(a, b));
}

void AUnitVehicle::SoundState_StopEngine()
{
    if (m_iEngineRunningSound != -1 && m_iEngineState == 2)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->StopSound(m_iEngineRunningSound);
        m_iEngineRunningSound = -1;
    }
    m_iEngineState = 0;
}

bool AUnitVehicle::IsOrderAllowed_JumpToSafariDepot()
{
    AMissionController* missions = g_oTheApp.GetRootTask()->GetMissionController();
    if (missions)
    {
        return !(missions->IsMissionSafari(-1) || missions->IsMissionAction(-1));
    }
    return true;
}

void AUnitVehicle::SetSoundPitch_EngineRunning(const float& pitch)
{
    float clipped = pitch;
    Toshi::TMath::Clip(clipped, 0.5f, 2.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPitch(m_iEngineRunningSound, clipped);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPosition(m_iEngineRunningSound, m_pSteer->GetPosition());
}

void AUnitVehicle::PlaySound_WaterSplash()
{
    int channel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(166, m_pSteer->GetPosition(), 1, 1.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPitch(channel, 2.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetVolume(channel, 2.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPaused(channel, false);
    channel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(169, m_pSteer->GetPosition(), 1, 1.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPitch(channel, 2.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetVolume(channel, 2.0f);
    g_oTheApp.GetRootTask()->GetSoundSystem()->SetPaused(channel, false);
}

void AUnitVehicle::PostDeserialiseLink()
{
    if (m_cJeepState == 3 || m_cJeepState == 4 || m_cJeepState == 5 || m_cJeepState == 6 || m_cJeepState == 7 || m_cJeepState == 8 || m_cJeepState == 9)
    {
        GetAnimatableObject()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(40), "Dent_Lp", 1.0f, AAnimationRef::DEFAULT_ANIM_SPEED, -1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
            AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    }
}

void AUnitVehicle::PlayExplodeAnimation()
{
    if (GetAnimatableObject()->IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(40), "destroy", false))
    {
        return;
    }
    m_ucVehicleFlags |= 0x40;
    m_unk13C = 0;
    GetAnimatableObject()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(40), "Dent_Lp", 1.0f, AAnimationRef::DEFAULT_ANIM_SPEED, -1.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    GetAnimatableObject()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(40), "Rock_Lp", AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    PlaySound_Explosion();
}

void AUnitVehicle::CreateSmoulderParticles()
{
    m_pSmokeParticles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateSmokeParticles(m_pSteer->GetPosition());
    m_pSmokeParticles->SetNumParticles(m_iNumSmoulderParticles);
}
