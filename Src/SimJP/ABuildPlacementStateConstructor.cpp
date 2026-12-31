// ABuildPlacementState: construction, destruction and the start of the state.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ABuildPlacementState.h"
#include "ADefaultState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AGUISystem.h"
#include "AInputHandler.h"
#include "ALocale.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASafariNetworkManager.h"
#include "ASimJPTerrain.h"
#include "AApplication.h"
#include "AStateClasses.h"
#include "AUnitStaff.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ABuildPlacementState::ABuildPlacementState(const char* modelName)
    : m_pPlacement(&m_oGhostPlacement), m_unk130(0.0f), m_unk134(0.0f), m_unk138(0.7f)
{
    m_pPlacement->m_oUnitName = modelName;
    m_unk114 = false;
    m_pUnitClass = Toshi::TClass::Find("AUnitBalloon", &AUnitStaff::m_sClass);
}

ABuildPlacementState::~ABuildPlacementState()
{
    Toshi::TTerrainInterface* terrain = AParkManager::GetTerrain();
    for (short i = 0; i < m_oGhostPlacement.m_iNumDecals; i++)
    {
        terrain->DestroyDecal(m_oGhostPlacement.m_ppDecals[i]);
    }
    tfree(m_oGhostPlacement.m_ppDecals);
    tfree(m_oGhostPlacement.m_pExits);
    for (short j = 0; j < m_oPlacement.m_iNumDecals; j++)
    {
        terrain->DestroyDecal(m_oPlacement.m_ppDecals[j]);
    }
    tfree(m_oPlacement.m_ppDecals);
    tfree(m_oPlacement.m_pExits);
}

void ABuildPlacementState::OnInsertion()
{
    AGameState::OnInsertion();
    ACameraManager::GetCameraManager()->GetActiveCamera()->GotoMaxHeight();
    if (g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1))
    {
        ADefaultState* state = static_cast<ADefaultState*>(g_oTheApp.GetRootTask()->GetRootStateController()->GetState(ADefaultState::m_sClass));
        state->GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    }
    if (LoadTraits())
    {
        CreateDecalArray();
        AParkManager::GetPlayerInfo()->SetMoneyPreview(m_pPlacement->m_uiCost, static_cast<APlayerInfo::MoneyType>(8), m_pPlacement->m_oScreenName);
    }
    else
    {
        m_pPlacement->m_oUnitName = L"";
    }
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x5704B));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(4),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(CanRotateThing() ? 0x89 : 0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0x71), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    g_oTheApp.GetRootTask()->GetInputSystem()->f667e20();
    if (m_pPlacement->m_bCanRotate)
    {
        m_oHintMessage = ALocale::FormatTags(0x1400);
    }
    else
    {
        m_oHintMessage = Toshi::TLString();
    }
    m_oHUDState.SetHintMessage(m_oHintMessage, 0.0f);
    AParkManager::GetSafariNetworkManager()->RefreshTerrainFlags();
}