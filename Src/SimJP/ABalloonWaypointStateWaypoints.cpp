// ABalloonWaypointState: placing the points of a balloon ride.
#include "AStateClasses.h"
#include "TLightingNode.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AInstanceNode.h"
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AActiveUnit.h"
#include "AApplication.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGameController.h"
#include "ARenderer.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "ATacMapState.h"
#include "ATarget.h"
#include "AUnitManager.h"
#include "AUnitStaff.h"
#include "AVisBalloonComponent.h"
#include "TKernelInterface.h"
#include "TNodeWrapper.h"
#include "TScheduler.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern float g_8c52f4;

extern float g_8c52f8;

ABalloonWaypointState::ABalloonWaypointState(AUnit& balloon, Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >& waypoints)
    : m_pBalloon(&balloon), m_pWaypoints(&waypoints), m_pCurrentWaypoint(0), m_unk6C(0), m_fHeight((m_scfMaxHeight + m_scfMinHeight) / 2.0f),
      m_fWaypointListDistance(0.0f)
{
    m_iMaxWaypoints = g_8c52f4;
    m_fMaxDistance = g_8c52f8;
}

bool ABalloonWaypointState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    bool handled = true;
    switch (command)
    {
    case 0x71:
        if (IsValidWaypointPos())
        {
            g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(9);
            AddCurrentWaypoint();
            UpdateContextButtons();
        }
        break;
    case 0x8C:
        DeleteLastWaypoint();
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(5);
        UpdateContextButtons();
        break;
    case 0x87:
        TransferControl(new ATacMapState());
        break;
    case 0x11:
        handled = AGameState::ProcessCommand(static_cast<AGUICommands::eSimJPCommandEnum>(5), widget);
        break;
    default:
        handled = false;
        break;
    }
    if (!handled)
    {
        handled = AGameState::ProcessCommand(command, widget);
    }
    return handled;
}

void ABalloonWaypointState::OnInsertion()
{
    AGameState::OnInsertion();
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator it = m_pWaypoints->Begin();
    Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator next = it;
    ++next;
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    while (it != Toshi::TNodeList<Toshi::TNodeWrapper<AUnit> >::Iterator(m_pWaypoints->End()))
    {
        AUnitManager::GetUnitManager()->DestroyUnit(it->GetObject());
        delete m_pWaypoints->Remove(it.Get());
        it = next;
        ++next;
    }
    SetAllWaypointsVisible(false);
    m_pCurrentWaypoint = CreateWaypointUnit();
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    camera->SetDistance(camera->ConstMaxDistance(), true);
    camera->SetPitch(camera->ConstMaxPitch(), true);
    ARenderer::PreRenderEvent event;
    OnPreRenderEvent(g_oTheApp.GetRootTask()->GetARenderer(), &event);
}

void ABalloonWaypointState::OnRemoval()
{
    AUnitManager::GetUnitManager()->DestroyUnit(m_pCurrentWaypoint);
    m_pCurrentWaypoint = 0;
    if (m_pWaypoints && m_pWaypoints->Count() > 0)
    {
        const AVisibleUnit* balloon = static_cast<const AVisibleUnit*>(m_pBalloon);
        const AUnitComponent* component = balloon->GetComponentExactly(AVisBalloonComponent::m_sClass);
        const_cast<AVisBalloonComponent*>(static_cast<const AVisBalloonComponent*>(component))->SetPathComplete();
    }
    SetAllWaypointsVisible(true);
    AGameState::OnRemoval();
}

void ABalloonWaypointState::OnActivate()
{
    AScrollingState::OnActivate();
    UpdateContextButtons();
    m_fWaypointListDistance = CalcWaypointListDist();
    m_oPreRenderListener.Disconnect();
    m_oPreRenderListener.Connect(&g_oTheApp.GetRootTask()->GetARenderer()->GetPreRenderEmitter(), this, OnPreRenderEventHandler, 0);
}

void ABalloonWaypointState::OnDeactivate()
{
    m_oPreRenderListener.Disconnect();
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    AScrollingState::OnDeactivate();
}

void ABalloonWaypointState::MoveWaypointInput(float x, float y)
{
    ACamera* camera = g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
    Toshi::TVector3 forward;
    Toshi::TVector3 right;
    camera->GetHorizontalForward(forward);
    camera->GetHorizontalRight(right);
    float deltaTime = g_oTheApp.GetKernel()->GetScheduler()->GetCurrentTimeDelta();
    SetCurrWaypointPos(m_vCurrentPosition + (forward * -deltaTime * y * 100.0f + right * deltaTime * x * 100.0f));
}

bool ABalloonWaypointState::IsValidWaypointPos()
{
    return !TooCloseToExistingWaypoint() && !BalloonRideTooFar() && m_pWaypoints->Count() < m_iMaxWaypoints && m_pCurrentWaypoint != 0;
}

void ABalloonWaypointState::DeleteLastWaypoint()
{
    Toshi::TNodeWrapper<AUnit>* waypoint = m_pWaypoints->Tail();
    if (waypoint != m_pWaypoints->End())
    {
        AUnit* unit = waypoint->GetObject();
        AUnitManager::GetUnitManager()->DestroyUnit(unit);
        delete m_pWaypoints->Remove(waypoint);
    }
    m_fWaypointListDistance = CalcWaypointListDist();
}

void ABalloonWaypointState::AddCurrentWaypoint()
{
    Toshi::TNodeWrapper<AUnit>* waypoint = new Toshi::TNodeWrapper<AUnit>(m_pCurrentWaypoint);
    SetWaypointValid(m_pCurrentWaypoint, true);
    m_pWaypoints->InsertTail(waypoint);
    m_pCurrentWaypoint = CreateWaypointUnit();
    SetCurrWaypointPos(m_vCurrentPosition);
    m_fWaypointListDistance = CalcWaypointListDist();
}

AUnitStaff* ABalloonWaypointState::CreateWaypointUnit() const
{
    AUnitStaff* waypoint = static_cast<AUnitStaff*>(AUnitManager::GetUnitManager()->CreateUnit(m_scoWaypointUnitName, Toshi::TVector3::VEC_ZERO, Toshi::TVector3::VEC_POSX));
    waypoint->SetDepot(m_pBalloon);
    return waypoint;
}

void ABalloonWaypointState::UpdateContextButtons()
{
    bool isValid = IsValidWaypointPos();
    AGUIGameHUD& hud = m_oHUDState;
    int numWaypoints = m_pWaypoints->Count();
    hud.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(0x11), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(isValid ? 0x71 : 0), static_cast<AGUICommands::eSimJPCommandEnum>(numWaypoints > 0 ? 0x8C : 0));
}

bool ABalloonWaypointState::OnPreRenderEvent(ARenderer* renderer, ARenderer::PreRenderEvent* event)
{
    if (m_pCurrentWaypoint)
    {
        g_oTheApp.GetRootTask()->GetCameraManager()->GetActiveCamera();
        SetCurrWaypointPos(g_oTheApp.GetRootTask()->GetGameController()->GetTarget()->GetTargettedTerrain());
        m_pCurrentWaypoint->UpdateAesthetics(0.0f);
    }
    return true;
}

bool ABalloonWaypointState::BalloonRideTooFar()
{
    float distance = CalcTotalDist();
    return distance > m_fMaxDistance;
}

void ABalloonWaypointState::SetWaypointValid(AUnit* waypoint, bool valid)
{
    if (waypoint)
    {
        Toshi::TGFXFileInstanceObject* instance = static_cast<AVisibleUnit*>(waypoint)->GetAnimatableObject()->GetModelInstance()->m_pInstanceNode->GetInstance();
        if (instance)
        {
            Toshi::TTransformObject* transform = instance->GetTransformObject();
            transform->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(valid ? 0 : 4));
        }
    }
}
