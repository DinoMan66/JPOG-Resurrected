// AFossilHuntDialog: the world map, the map of a hunting ground and the answers to the questions about them.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AApplication.h"
#include "AFossilHuntDigSite.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundMap.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntRegionMap.h"
#include "AGUISystem.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "TGUIInputContext.h"
#include "TGUIScreen.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

AFossilHuntDialog::~AFossilHuntDialog()
{
    if (m_pWorldMap != 0)
    {
        m_pWorldMap->GetParentWidget()->RemoveWidget(m_pWorldMap);
        delete m_pWorldMap;
    }
    if (m_pGroundMap != 0)
    {
        m_pGroundMap->GetParentWidget()->RemoveWidget(m_pGroundMap);
        delete m_pGroundMap;
    }
    m_unk90->SetParameter(0, Toshi::TLString());
    m_unk7C->SetParameter(0, Toshi::TLString());
}

bool AFossilHuntDialog::OnDeactivate()
{
    ASoundManager::GetInstance()->StopSound(m_iAmbientSound);
    m_iAmbientSound = -1;
    ASoundManager::UnPause(true);
    g_oTheApp.GetRootTask()->UnloadMaterialLibrary(3);
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(2);
    sm_pCurrentGround = 0;
    m_pWorldMap->GetScreen()->ReleasePointer(m_pWorldMap);
    m_pWorldMap->SetOwnerDialog(0);
    m_pGroundMap->SetOwnerDialog(0);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(Toshi::TLString(), 0.0f);
    return AFullScreenDialog::OnDeactivate();
}

bool AFossilHuntDialog::OnUpdate(float deltaTime)
{
    if (m_pWorldMap->IsVisible())
    {
        m_pWorldMap->OnUpdate(deltaTime);
    }
    if (m_pGroundMap->IsVisible())
    {
        m_pGroundMap->OnUpdate(deltaTime);
    }
    return AGameDialog::OnUpdate(deltaTime);
}

// Shows the world map with a hunting ground selected.
void AFossilHuntDialog::SelectHuntingGround(AFossilHuntGround* ground)
{
    if (!m_pWorldMap->IsVisible())
    {
        m_pWorldMap->SetVisible(true);
    }
    if (m_pGroundMap->IsVisible() == true)
    {
        m_pGroundMap->SetVisible(false);
    }
    GetGUIDialog()->SetDefaultFocus(m_pWorldMap);
    m_pWorldMap->SetSelectedRegion(ground);
    m_pWorldMap->RequestFocus();
    GetGUIDialog()->GetScreen()->GetInputContext()->UpdateStatusDisplay();
    SetInfoForHuntingGround(ground);
}

// Shows the map of a hunting ground with a dig site selected.
void AFossilHuntDialog::SelectDigSite(AFossilHuntDigSite* digSite)
{
    if (!m_pGroundMap->IsVisible())
    {
        m_pGroundMap->SetVisible(true);
    }
    if (m_pWorldMap->IsVisible() == true)
    {
        m_pWorldMap->SetVisible(false);
    }
    sm_pCurrentGround = digSite->GetHuntGround();
    GetGUIDialog()->SetDefaultFocus(m_pGroundMap);
    if (digSite != 0)
    {
        static_cast<AFossilHuntGroundMap*>(m_pGroundMap)->SetHuntGround(digSite->GetHuntGround());
        m_pGroundMap->SetRegionList(*digSite->GetList());
        m_pGroundMap->SetSelectedRegion(digSite);
    }
    m_pGroundMap->RequestFocus();
    GetGUIDialog()->GetScreen()->GetInputContext()->UpdateStatusDisplay();
    Toshi::TLString hint = Toshi::TSystem::GetLocale()->Get(0x3818);
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
}

bool AFossilHuntDialog::OnBuyTeamResponse(AFossilHuntDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        int cost;
        bool isAvailable;
        GetCostForNextTeam(cost, isAvailable);
        AParkManager::GetPlayerInfo()->HaveCost(cost, static_cast<APlayerInfo::MoneyType>(6));
        AParkManager::GetFossilHuntManager()->m_iMaxTeams++;
    }
    return false;
}

void AFossilHuntDialog::OnMapFocusChange(AFossilHuntRegionMap* map)
{
    if (m_pWorldMap == map)
    {
        SetInfoForHuntingGround(static_cast<AFossilHuntGround*>(m_pWorldMap->GetSelectedRegion()));
    }
}
