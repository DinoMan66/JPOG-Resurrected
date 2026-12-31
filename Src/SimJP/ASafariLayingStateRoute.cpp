// ASafariLayingState: activation, the decals and the stack of costs.
#include "ASafariLayingState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AApplication.h"
#include "AParkManager.h"
#include "APositionArrow.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASafariNetwork.h"
#include "ASafariNetworkManager.h"
#include "ASimJPTerrain.h"
#include "TNewDelete.h"
#include "TSystem.h"
#include "AWallManager.h"
#include "AGameController.h"
#include "ATerrainSelection.h"

extern AApplication g_oTheApp;

extern float g_8c5100;

extern float g_8c5104;

extern float g_8c5108;

extern float g_8c5124;

ASafariLayingState::ASafariLayingState()
    : m_ucFlags(0), m_unk160(0.0f), m_unk164(0.0f), m_unk198(false), m_unk199(true), m_pCurrentCost(0), m_unk1B4(true), m_pArrow(0)
{
    Init();
}

void ASafariLayingState::Init()
{
    m_pArrow = new APositionArrow;
    m_pArrow->SetTerrainHeightOffset(g_8c5100);
    m_pArrow->SetWaveFreq(g_8c5108);
    m_pArrow->SetWaveAmplitude(g_8c5104);
    m_ucFlags |= 6;
    AllocateDecals();
    AllocateCostStack();
    m_pCurrentCost = m_oCosts.Head();
    m_pShownCost = m_pCurrentCost;
    CostListPush();
}

void ASafariLayingState::OnActivate()
{
    AScrollingState::OnActivate();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0x8C),
        static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TSystem::GetLocale()->Get(0x1472), 0.0f);
}

void ASafariLayingState::OnInsertion()
{
    AGameState::OnInsertion();
    ACamera* camera = ACameraManager::GetCameraManager()->GetActiveCamera();
    camera->GotoMaxHeight();
    const Toshi::TVector3& focalPoint = camera->GetFocalPoint();
    camera->SetFocalPoint(Toshi::TVector3(m_oEnd.x, focalPoint.y, m_oEnd.y), true);
}

void ASafariLayingState::OnDeactivate()
{
    AScrollingState::OnDeactivate();
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
}

void ASafariLayingState::OnRemoval()
{
    AGameState::OnRemoval();
    if (m_pNetwork && !m_pNetwork->IsNetworkComplete(m_oStart, m_oEnd))
    {
        m_pNetwork->ResetNetwork();
    }
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
}

void ASafariLayingState::DestroyDecals()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    for (Toshi::TNodeList<ADecalNode>::Iterator it = m_oDecals.Begin(); it != m_oDecals.End(); ++it)
    {
        if (it->m_pDecal)
        {
            terrain->DestroyDecal(it->m_pDecal);
            it->m_pDecal = 0;
        }
    }
    m_oDecals.DeleteAll();
}

void ASafariLayingState::MoveDecalsToEmptyList()
{
    ASimJPTerrain* terrain = AParkManager::GetTerrain();
    while (!m_oDecals.IsEmpty())
    {
        ADecalNode* decal = m_oDecals.RemoveTail();
        if (decal->m_pDecal)
        {
            terrain->DestroyDecal(decal->m_pDecal);
            decal->m_pDecal = 0;
        }
        m_oFreeDecals.InsertTail(decal);
    }
}

void ASafariLayingState::CostListPush()
{
    if (m_pCurrentCost)
    {
        m_pCurrentCost = m_pCurrentCost->Next();
    }
    if (m_pCurrentCost == m_oCosts.Tail())
    {
        AllocateCostStack();
    }
    m_pShownCost = m_pCurrentCost;
}

void ASafariLayingState::CostListPop()
{
    if (m_pCurrentCost != m_oCosts.Head())
    {
        if (m_pCurrentCost)
        {
            m_pCurrentCost = m_pCurrentCost->Prev();
        }
        m_pShownCost = m_pCurrentCost;
    }
}

void ASafariLayingState::AllocateCostStack()
{
    for (int i = 0; i < 10; i++)
    {
        m_oCosts.InsertTail(new ACostNode);
    }
}

void ASafariLayingState::AddDecal(Toshi::TVector2& position, const Toshi::TVector3& colour)
{
    ATerrainSelection* terrainSelection = AParkManager::GetTerrainSelection();
    AGameController* gameController = g_oTheApp.GetRootTask()->GetGameController();
    float alpha = g_8c5124;
    terrainSelection->AddUIFootPrint(static_cast<unsigned int>(position.x), static_cast<unsigned int>(position.y), ATerrainSelection::UIROT_0,
                                     alpha, colour, gameController->GetMaterial(4));
}
