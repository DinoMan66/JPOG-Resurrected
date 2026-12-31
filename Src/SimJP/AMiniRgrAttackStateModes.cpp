// AMiniRgrAttackState: the modes.
#include "AMiniRgrAttackState.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "ACameraManager.h"
#include "ACamera.h"
#include "AGUISystem.h"
#include "AMusicManager.h"
#include "AUnitHelicopterCommon.h"
#include "AUnitManager.h"
#include "AUnit.h"

bool AMiniRgrAttackState::IsValidMode(AMiniRgrAttackState::Mode mode)
{
    return IsUtilMode(mode) || IsShootMode(mode) || mode == 2;
}

bool AMiniRgrAttackState::OnCameraUpdate(ACameraMove::DynamicCameraTransition* transition, ACameraMove::DynamicCameraUpdateEvent* event)
{
    UpdateCamera(transition->GetCamera(), m_eViewPosition);
    return true;
}

void AMiniRgrAttackState::OnRemoval()
{
    m_oCopterListener.Disconnect();
    AGUISystem::GetGUISystem()->RemoveHudElement(&m_oModeHud);
    if (GetOwner())
    {
        GetCopter()->NotifyMiniGameFinished();
    }
    if (AMusicManager::GetInstance()->GetCurrentTrack() == 13 || AMusicManager::GetInstance()->GetCurrentTrack() == 14)
    {
        AMusicManager::GetInstance()->EndCurrentTrack();
    }
    AMiniGameState::OnRemoval();
}

extern AApplication g_oTheApp;

void AMiniRgrAttackState::SetCameraPos(CameraPosition position)
{
    switch (position)
    {
    case 0:
        m_fFollowAngleHorizontal = 0.0f;
        m_fFollowAngleVertical = ms_cfPosAboveVertAngle;
        m_unk50 = 15.0f;
        SetCameraType(static_cast<CameraType>(1));
        break;
    case 1:
        m_fFollowAngleHorizontal = 0.0f;
        m_fFollowAngleVertical = ms_cfPosBehindVertAngle;
        m_unk50 = 0.0f;
        SetCameraType(static_cast<CameraType>(1));
        break;
    case 2:
        SetCameraType(static_cast<CameraType>(2));
        break;
    case 3:
    {
        SetCameraType(static_cast<CameraType>(4));
        ACameraMove::Camera view;
        UpdateCamera(view, static_cast<CameraPosition>(3));
        ACamera* camera = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
        camera->SetDistance(0.0f, false);
        camera->SetFocalPoint(view.GetPosition(), false);
        Toshi::TQuaternion facing;
        view.GetFacing(facing);
        camera->SetFacing(facing);
        break;
    }
    }
    m_unk910 = m_eCameraPosition;
    m_eCameraPosition = position;
}

void AMiniRgrAttackState::SetIsScenario(bool scenario)
{
    AMiniGameState::SetIsScenario(scenario);
    if (scenario)
    {
        static_cast<AUnitHelicopter*>(GetOwner())->SetFuelTankSize(-1.0f);
        SetModeAvailable(0, false);
        SetModeAvailable(3, false);
        SetModeAvailable(4, false);
        SetModeAvailable(5, false);
        SetModeAvailable(6, false);
        SetModeAvailable(7, false);
        SetModeAvailable(8, false);
        SetModeAvailable(9, false);
        SetModeAvailable(10, false);
        SetModeAvailable(1, true);
        SetModeAvailable(2, true);
    }
    else
    {
        static_cast<AUnitHelicopter*>(GetOwner())->SetDefaultFuelTankSize();
        for (int i = 0; i < NUM_MODES; i++)
        {
            SetModeAvailable(i, true);
        }
    }
}

// Collects the units that the current mode can be used on
void AMiniRgrAttackState::Imp_UpdateTargets()
{
    AMiniGameState::Imp_UpdateTargets();
    switch (m_eMode)
    {
    case 3:
    {
        if (!(m_uiSedateFlags & 3))
        {
            break;
        }
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                AddTarget(it->m_oProxy);
            }
        }
        break;
    }
    case 4:
    {
        if (!m_uiRetireFlags)
        {
            break;
        }
        Toshi::TManagedPtr<AUnitProxy> proxy;
        Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
        for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it.Get()))
            {
                proxy = it->m_oProxy;
                AddTarget(proxy);
            }
        }
        break;
    }
    case 5:
    case 6:
    case 8:
    {
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                AddTarget(it->m_oProxy);
            }
        }
        break;
    }
    case 7:
    {
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_VISITORS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                AddTarget(it->m_oProxy);
            }
        }
        break;
    }
    // the other tools have no targets
    case 9:
    case 10:
        break;
    }
}

// The units that the current mode can be used on
int AMiniRgrAttackState::NumPossibleTargets() const
{
    int count = 0;
    switch (m_eMode)
    {
    case 3:
    {
        if (!(m_uiSedateFlags & 3))
        {
            break;
        }
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                count++;
            }
        }
        break;
    }
    case 4:
    {
        if (!m_uiRetireFlags)
        {
            break;
        }
        Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
        for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it.Get()))
            {
                count++;
            }
        }
        break;
    }
    case 5:
    case 6:
    {
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_DINOSAURS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                count++;
            }
        }
        break;
    }
    case 7:
    {
        Toshi::TNodeList<AUnitProxyNode>& units = AUnitManager::GetUnitManager()->GetTypeLookupList(AUnitManager::UNITLIST_VISITORS);
        for (Toshi::TNodeList<AUnitProxyNode>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnitProxyNode>::Iterator(units.End()); ++it)
        {
            if (IsValidTarget(it->GetUnit()))
            {
                count++;
            }
        }
        break;
    }
    // the other tools have no targets
    case 8:
    case 9:
    case 10:
        break;
    }
    return count;
}

// Changes to another weapon or tool. Position 6 (NUM_CAMERA_POSITIONS) takes the usual camera of the mode
void AMiniRgrAttackState::SetMode(Mode mode, AMiniGameState::State state, CameraPosition position)
{
    if (!m_abModeEnabled[mode])
    {
        return;
    }
    m_unk78C = m_eMode;
    m_eMode = mode;
    m_unk788 = false;
    if (position == NUM_CAMERA_POSITIONS)
    {
        if (IsUtilMode(m_eMode))
        {
            position = static_cast<CameraPosition>(0);
        }
        else if (IsShootMode(m_eMode))
        {
            position = static_cast<CameraPosition>(2);
        }
        else
        {
            position = static_cast<CameraPosition>(1);
        }
    }
    if (!IsUtilMode(m_eMode) && IsUtilMode(m_unk78C))
    {
        m_eLastUtilMode = m_unk78C;
    }
    if (!IsShootMode(m_eMode) && IsShootMode(m_unk78C))
    {
        m_eLastShootMode = m_unk78C;
    }
    if (m_eMode != 8 && m_unk78C == 8)
    {
        m_bTargettingRectical = true;
    }
    if (m_eMode != 7 && m_unk78C == 7)
    {
        m_unk9B0 = false;
        SetUtilModeTargetEnable(false);
    }
    m_unk7B4 = true;
    if (IsShootMode(m_eMode))
    {
        state = static_cast<State>(1);
    }
    else if (m_eMode == 2)
    {
        m_unk7B4 = false;
    }
    UpdateItemCount();
    switch (m_eMode)
    {
    case 3:
        SetWeapon(static_cast<AShootingUnitComponent::Weapon>(5));
        ReloadWeapon();
        break;
    case 4:
        SetWeapon(static_cast<AShootingUnitComponent::Weapon>(1));
        ReloadWeapon();
        break;
    case 5:
        SetWeapon(static_cast<AShootingUnitComponent::Weapon>(5));
        ReloadWeapon();
        break;
    case 6:
        SetWeapon(static_cast<AShootingUnitComponent::Weapon>(5));
        ReloadWeapon();
        break;
    case 7:
        m_unk9B0 = true;
        SetUtilModeTargetEnable(true);
        break;
    case 8:
        m_bTargettingRectical = false;
        break;
    case 9:
        m_unk8E8 = true;
        break;
    case 10:
        m_unk8E8 = false;
        break;
    }
    if (position == m_eCameraPosition)
    {
        if (state != m_eState)
        {
            SetState(state);
        }
    }
    else
    {
        SetStateWithCameraMove(state, position);
    }
    HideHintMessage();
    if (m_eMode != 1)
    {
        m_oModeHud.f5afa60(m_eMode);
    }
}
