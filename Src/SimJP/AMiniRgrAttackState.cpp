// AMiniRgrAttackState: the mini game of attacking from the helicopter.
#include "AMiniRgrAttackState.h"
#include "TNewDelete.h"
#include "AFollowCamera.h"
#include "AMiniGameFollowCamera.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AParticles.h"
#include "AParticleSystem.h"
#include "ARootTask.h"

extern AApplication g_oTheApp;

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniRgrAttackState)

void AMiniRgrAttackState::SetSedateFlags(unsigned int flags)
{
    m_uiSedateFlags = flags;
}

void AMiniRgrAttackState::SetRetireFlags(unsigned int flags)
{
    m_uiRetireFlags = flags;
}

bool AMiniRgrAttackState::IsShootMode(AMiniRgrAttackState::Mode mode)
{
    if (mode == 3 || mode == 4 || mode == 5 || mode == 6)
    {
        return true;
    }
    return false;
}

bool AMiniRgrAttackState::IsUtilMode(AMiniRgrAttackState::Mode mode)
{
    if (mode == 7 || mode == 8 || mode == 9 || mode == 10)
    {
        return true;
    }
    return false;
}

void AMiniRgrAttackState::GetTargetPos(Toshi::TVector3& position)
{
    position = m_oTargetPos;
}

void AMiniRgrAttackState::ClearState_UserDriveVehicle()
{
    AMiniGameState::ClearState_UserDriveVehicle();
}

void AMiniRgrAttackState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}

AUnitHelicopterCommon* AMiniRgrAttackState::GetCopter() const
{
    return (AUnitHelicopterCommon*)GetOwner();
}

bool AMiniRgrAttackState::IsCameraMoveRunning() const
{
    return m_pCameraMove->m_bRunning || m_eCameraPosition == 5;
}

bool __stdcall AMiniRgrAttackState::OnCopterMiniGameEventHandler(AMiniRgrAttackState* state, AUnitHelicopterCommon* copter, AUnitHelicopterCommon::MiniGameEvent* event)
{
    return state->OnCopterMiniGameEvent(copter, event);
}

bool __stdcall AMiniRgrAttackState::OnCameraUpdateHandler(AMiniRgrAttackState* state, ACameraMove::DynamicCameraTransition* transition, ACameraMove::DynamicCameraUpdateEvent* event)
{
    return state->OnCameraUpdate(transition, event);
}

bool __stdcall AMiniRgrAttackState::OnPreRenderEventHandler(AMiniRgrAttackState* state, ARenderer* renderer, ARenderer::PreRenderEvent* event)
{
    return state->OnPreRenderEvent(renderer, event);
}

bool AMiniRgrAttackState::IsValidTarget(AUnit* unit) const
{
    return IsPossibleTarget(unit, m_eMode);
}

// the helicopter item that each attack mode uses
AUnitHelicopterCommon::ItemType AMiniRgrAttackState::GetItemType(Mode mode) const
{
    AUnitHelicopterCommon::ItemType type = static_cast<AUnitHelicopterCommon::ItemType>(0);
    switch (mode)
    {
    case 3:
        type = static_cast<AUnitHelicopterCommon::ItemType>(1);
        break;
    case 4:
        type = static_cast<AUnitHelicopterCommon::ItemType>(2);
        break;
    case 5:
        type = static_cast<AUnitHelicopterCommon::ItemType>(3);
        break;
    case 6:
        type = static_cast<AUnitHelicopterCommon::ItemType>(4);
        break;
    case 9:
        type = static_cast<AUnitHelicopterCommon::ItemType>(5);
        break;
    case 10:
        type = static_cast<AUnitHelicopterCommon::ItemType>(6);
        break;
    }
    return type;
}

void AMiniRgrAttackState::SetState_UserDriveVehicle()
{
    AMiniGameState::SetState_UserDriveVehicle();
    m_unk780 = 0;
    GetFollowCamera()->SetFlag(static_cast<ACamera::FLAGS>(10), false);
    if (m_eCameraPosition == 0)
    {
        GetFollowCamera()->SetForwardsOffsetHack(8.0f);
    }
    else
    {
        GetFollowCamera()->SetForwardsOffsetHack(0.0f);
    }
}

// The order in which the next and the previous mode are looked for
const AMiniRgrAttackState::Mode AMiniRgrAttackState::sm_ceModeOrder[NUM_MODES] = {
    static_cast<Mode>(3),
    static_cast<Mode>(7),
    static_cast<Mode>(8),
    static_cast<Mode>(5),
    static_cast<Mode>(4),
    static_cast<Mode>(6),
    static_cast<Mode>(9),
    static_cast<Mode>(10),
    static_cast<Mode>(11),
    static_cast<Mode>(11),
    static_cast<Mode>(11)
};

AMiniRgrAttackState::Mode AMiniRgrAttackState::GetNextMode(int direction, bool (__stdcall* filter)(Mode)) const
{
    Mode mode = m_eMode;
    int current;
    for (current = 0; current < NUM_MODES; current++)
    {
        if (sm_ceModeOrder[current] == mode)
        {
            break;
        }
    }
    for (int next = current + direction; ; next += direction)
    {
        if (next >= NUM_MODES)
        {
            next = 0;
        }
        else if (next < 0)
        {
            next = NUM_MODES - 1;
        }
        if (next == current)
        {
            break;
        }
        mode = sm_ceModeOrder[next];
        if (filter(mode) && m_abModeEnabled[mode])
        {
            break;
        }
    }
    return mode;
}

void AMiniRgrAttackState::CreateBloodParticles(const Toshi::TVector3& position, const Toshi::TVector3& direction)
{
    ASplashParticles* particles = g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateSplashParticles(
        position, direction, m_pBloodSetting->m_unk78, m_pBloodSetting->m_unk7C, m_pBloodSetting->m_unk74, m_pBloodSetting->m_unk6C,
        m_pBloodSetting->m_unk70, 1.0f);
    if (particles != 0)
    {
        particles->SetMaterial(AParticleSystem::MATERIAL_SMOKE2);
        particles->SetNumParticles(m_pBloodSetting->m_iNumParticles);
        particles->vf22(m_pBloodSetting->m_afStartColour);
        particles->vf24(m_pBloodSetting->m_afEndColour);
        particles->m_unk4C = m_pBloodSetting->m_unk80;
        particles->vf20(m_pBloodSetting->m_unkB0, m_pBloodSetting->m_unk84);
        particles->m_unkC8 = m_pBloodSetting->m_unk48;
        particles->m_unkC4 = m_pBloodSetting->m_unk44;
        particles->m_unkC0 = m_pBloodSetting->m_unk40;
        particles->m_unkBC = m_pBloodSetting->m_unk80;
        particles->m_unkBC = m_pBloodSetting->m_unk80;
    }
}
