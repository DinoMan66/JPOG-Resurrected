// AUnitArtifact::EmitLureGas: a lure opens and lets out its gas. Apart from the unit's other functions (TU-split rule).
#include "AUnitArtifact.h"
#include "AAnimParticleLibrary.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParticleSystem.h"
#include "AParticles.h"
#include "ARootTask.h"
#include "ASoundManager.h"

extern AApplication g_oTheApp;

void AUnitArtifact::EmitLureGas()
{
    AAnimatableObject* object = m_pAnimatableObject;
    object->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(0x1F), "door_up", AAnimationRef::DEFAULT_ANIM_WEIGHT,
                                          AAnimationRef::DEFAULT_ANIM_SPEED, AAnimationRef::DEFAULT_ANIM_LOOP,
                                          AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY,
                                          AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION,
                                          AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    int channel = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(714, m_oDynamics.m_oPosition);
    if (channel != -1)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->SetPitch(channel, 0.5f);
    }
    Toshi::TCString settingName = IsCarnivoreLure() ? Toshi::TCString("Lure_Carn") : Toshi::TCString("Lure_Herb");
    AAnimParticleLibrary::AAnimParticleSetting* setting =
        g_oTheApp.GetRootTask()->GetParticleSystem()->GetAnimParticleLibrary()->GetSetting(settingName);
    AParticleSystem* particleSystem = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem();
    m_pParticles = particleSystem->CreateSplashParticles(m_oDynamics.m_oPosition, Toshi::TVector3::VEC_NEGY, setting->m_unk78, setting->m_unk7C,
                                                         setting->m_unk74, setting->m_unk6C, setting->m_unk70, 1.0f);
    if (m_pParticles != 0)
    {
        m_pParticles->SetMaterial(AParticleSystem::MATERIAL_SMOKE2);
        m_pParticles->SetNumParticles(setting->m_iNumParticles);
        m_pParticles->vf22(setting->m_afStartColour);
        m_pParticles->vf24(setting->m_afEndColour);
        m_pParticles->SetUnk4C(setting->m_unk80);
        m_pParticles->vf20(setting->m_unkB0, setting->m_unk84);
        m_pParticles->SetUnkC8(setting->m_unk48);
        m_pParticles->SetUnkC4(setting->m_unk44);
        m_pParticles->SetUnkC0(setting->m_unk40);
        m_pParticles->SetUnkBC(setting->m_unk80);
        m_pParticles->SetUnkBC(setting->m_unk80);
        m_pParticles->vf29(true);
        m_pParticles->vf30(true);
    }
}
