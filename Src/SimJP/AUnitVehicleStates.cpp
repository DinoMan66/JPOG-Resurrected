// AUnitVehicle: what follows from the state it is in.
#include "ASafariSteer.h"
#include "AUnitVehicle.h"
#include "AAnimatableObject.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ADefaultState.h"
#include "AMiniSafariState.h"
#include "ASoundManager.h"
#include "TNewDelete.h"
#include "AParticles.h"

extern AApplication g_oTheApp;

void AUnitVehicle::RecreateParticleState()
{
    switch (m_cJeepState)
    {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
    case 4:
        CreateSmokeParticles();
        CreateFireParticles();
        break;
    case 5:
    case 6:
        CreateSmoulderParticles();
        break;
    case 7:
    case 8:
    case 9:
        break;
    }
}

void AUnitVehicle::Imp_UpdateAesthetics(float deltaTime)
{
    UpdateVisuals2(deltaTime);
    Sound_Update(deltaTime);
    UpdateBreakDownProbability(deltaTime);
    if (m_cJeepState != 0)
    {
        UpdateExplodeState(deltaTime);
    }
    if (m_pAnimatableObject->IsRender())
    {
        DoDustEffect(deltaTime);
        DoWaterSplashEffect(deltaTime);
    }
    else
    {
        StopParticles(m_apWheelParticles[0]);
        StopParticles(m_apWheelParticles[1]);
        StopParticles(m_apWheelParticles[2]);
        StopParticles(m_apWheelParticles[3]);
        m_unkE0 = 2;
        m_unkE4 = 2;
        m_unkD8 = 2;
        m_unkDC = 2;
    }
    AVisibleUnit::Imp_UpdateAesthetics(deltaTime);
    m_fMinMailSpamTime = m_fMinMailSpamTime - deltaTime;
}

void AUnitVehicle::ExplodeJeep()
{
    if (m_cJeepState != 0)
    {
        return;
    }
    static_cast<ASafariSteer*>(m_pSteer)->ThrowEvent_JeepDestroyed();
    ASafariSteer* steer = static_cast<ASafariSteer*>(m_pSteer);
    steer->SetUserControlled(false);
    m_ucVehicleFlags |= 3;
    m_cJeepState = 1;
    steer->Command_SetUserControl(false);
    steer->StopSteer();
    m_fSmokeIntensity = 0.0f;
    m_fFireIntensity = 0.0f;
    m_fHealth = 0.0f;
    SetInactiveReason(static_cast<InactiveReason>(0));
    SoundState_StopEngine();
    ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
    if (state.IsA(AMiniSafariState::m_sClass) == true && static_cast<AMiniSafariState&>(state).GetOwner() == this)
    {
        state.ReturnToState(ADefaultState::m_sClass);
    }
}

void AUnitVehicle::PlaySound_EngineRunning()
{
    if (m_iEngineRunningSound == -1)
    {
        m_iEngineRunningSound = g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound3D(709, m_pSteer->GetPosition(), 1, 1.0f);
        SetSoundPitch_EngineRunning(0.5f);
        g_oTheApp.GetRootTask()->GetSoundSystem()->SetPaused(m_iEngineRunningSound, false);
    }
}

// The particles are left to the system: they stop following the vehicle and fade out
void AUnitVehicle::StopParticles(ASplashParticles*& particles)
{
    if (particles != 0)
    {
        particles->vf29(false);
        particles->vf30(false);
        particles->vf20(0, 0.0f);
        particles->SetNumParticles(particles->GetNumParticles());
        particles = 0;
    }
}
