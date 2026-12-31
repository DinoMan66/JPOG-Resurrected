// AFossilHuntDialog: construction (the two maps, the keys and the named fields of the page) and activation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "AApplication.h"
#include "AFossilHuntDigSite.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntGroundMap.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntWorldMap.h"
#include "AGUISystem.h"
#include "ALocale.h"
#include "AMessagePopupState.h"
#include "AMissionController.h"
#include "AParkEventSystem.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "PPropertyValue.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"
#include "TGUIWidgetAction.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

AFossilHuntDialog::AFossilHuntDialog()
    : AFullScreenDialog("AFossilHuntDialog"),
      m_pButtonBuyTeam(0),
      m_iAmbientSound(-1)
{
    m_oBackgroundPicture = Toshi::TSystem::GetCStringPool()->Get("Data/Matlibs/bkg_fossilhunt.tml");
    Toshi::TGUIWidget* mapPanel = m_pDialog->FindNamedChild("MapPanel");
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AFossilHuntManager* manager = AParkManager::GetFossilHuntManager();

    m_pWorldMap = new AFossilHuntWorldMap;
    m_pWorldMap->SetRegionList(manager->m_oHuntGrounds);
    m_pWorldMap->SetVisible(false);
    m_pWorldMap->SetPosition(m_pWorldMap->GetXOffset(), m_pWorldMap->GetYOffset());
    mapPanel->AddWidget(m_pWorldMap, false);

    m_pGroundMap = new AFossilHuntGroundMap;
    m_pGroundMap->SetVisible(false);
    m_pGroundMap->SetPosition(m_pGroundMap->GetXOffset(), m_pGroundMap->GetYOffset());
    mapPanel->AddWidget(m_pGroundMap, false);

    AGUIInputContext* input = AGUISystem::GetGUISystem()->GetInputContext();
    input->AddWidgetAction(m_pWorldMap, 0x30001, static_cast<AGUICommands::eSimJPCommandEnum>(0x6C));
    input->AddWidgetAction(m_pGroundMap, 0x30001, static_cast<AGUICommands::eSimJPCommandEnum>(0x6A));
    input->AddWidgetAction(m_pGroundMap, 0x30002, static_cast<AGUICommands::eSimJPCommandEnum>(0x6B));

    m_oBuyTeamListener.Connect(GetActionEmitter(static_cast<PGUIPushButton*>(m_pDialog->FindNamedChild("ButtonBuyTeam"))), this,
                               OnButtonBuyTeamAction, 0);
    m_pButtonBuyTeam = m_pDialog->FindNamedChild("ButtonBuyTeam");
    m_pUnkFC = 0;
    m_pUnk100 = input->AddWidgetAction(m_pWorldMap, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x6C));
    input->AddWidgetAction(m_pGroundMap, 0x10009, static_cast<AGUICommands::eSimJPCommandEnum>(0x6D));
    input->AddWidgetAction(m_pWorldMap, 0x1000A, static_cast<AGUICommands::eSimJPCommandEnum>(0x3D));
    input->AddWidgetAction(m_pGroundMap, 0x10009, static_cast<AGUICommands::eSimJPCommandEnum>(5));

    m_pTeamsPanel = m_pDialog->FindNamedChild("TeamsPanel");
    m_pTeamsBar = m_pDialog->FindNamedChild("TeamsBar");
    m_pUnlockedSitesLabel = m_pDialog->FindNamedChild("UnlockedSitesLabel");
    m_unk7C = m_pDialog->FindNamedChild("UnlockedSites");
    m_unk84 = m_pDialog->FindNamedChild("Location");
    m_pQuality = m_pDialog->FindNamedChild("Quality");
    m_pProgress = m_pDialog->FindNamedChild("Progress");
    m_pPeriod = m_pDialog->FindNamedChild("Period");
    m_unk90 = m_pDialog->FindNamedChild("Teams");
    m_unk90->SetParameter(0, locale->GetVolatile(L""));
}

// Fossil hunting is not available on Site B missions: the teams and the key that buys one are greyed out there.
bool AFossilHuntDialog::OnActivate()
{
    ASoundManager::Pause(true);
    g_oTheApp.GetRootTask()->UnloadMaterialLibrary(2);
    g_oTheApp.GetRootTask()->LoadMaterialLibrary(3);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    bool available = !g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1);
    if (m_pUnkFC != 0)
    {
        m_pUnkFC->SetEnabled(available);
        Toshi::TLString label;
        if (available)
        {
            label = locale->Get(0x2837);
        }
        m_pUnkFC->SetLabel(label);
    }
    if (m_pTeamsPanel != 0)
    {
        m_pTeamsPanel->SetVisible(available);
    }
    if (m_pButtonBuyTeam != 0)
    {
        m_pButtonBuyTeam->SetVisible(available);
        m_pButtonBuyTeam->SetEnabled(available);
    }
    m_pWorldMap->SetOwnerDialog(this);
    m_pGroundMap->SetOwnerDialog(this);
    m_pWorldMap->SetFixedSelectedRegion(false);
    m_pGroundMap->SetFixedSelectedRegion(false);
    m_pWorldMap->SetSelectedRegion(0);
    m_pGroundMap->SetSelectedRegion(0);
    m_pWorldMap->SetRegionList(AParkManager::GetFossilHuntManager()->m_oHuntGrounds);
    SelectHuntingGround(static_cast<AFossilHuntGround*>(m_pWorldMap->GetSelectedRegion()));
    AParkEventSystem::GetParkEventSystem()->AddEvent(0x91, false, 0, 0.0f);
    bool result = AFullScreenDialog::OnActivate();
    m_iAmbientSound = ASoundManager::GetInstance()->PlaySound(8);
    return result;
}

// The label of the key that unlocks or enters a hunting ground, and the hint for the world map. On Site B missions
// the hunting grounds cannot be unlocked, only entered.
void AFossilHuntDialog::SetInfoForHuntingGround(AFossilHuntGround* ground)
{
    bool siteB = g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1);
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (ground != 0)
    {
        bool unlocked = ground->IsUnlocked();
        bool enabled = ground->IsEnabled();
        Toshi::TLString label;
        if (unlocked)
        {
            if (!siteB)
            {
                label = locale->Get(0x2835);
            }
        }
        else if (enabled)
        {
            if (siteB)
            {
                label = locale->Get(0x2838);
            }
            else
            {
                label = locale->Get(0x2839);
            }
        }
        m_pUnk100->SetLabel(label);
    }
    Toshi::TLString hint;
    if (siteB)
    {
        if (AParkManager::GetFossilHuntManager()->IsAllHuntingGroundSetsUnlocked())
        {
            hint = locale->Get(0x381C);
        }
        else
        {
            hint = locale->Get(0x381B);
        }
    }
    else
    {
        if (AParkManager::GetFossilHuntManager()->IsAnyHuntingGroundSetsWaitingForUser())
        {
            hint = locale->Get(0x381A);
        }
        else
        {
            hint = locale->Get(0x3819);
        }
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    AGUISystem::GetGUISystem()->GetInputContext()->UpdateStatusDisplay();
}

// The question whether to buy one more fossil hunting team, or the message why none can be bought: before the park
// opens, when no more teams are on offer, and when the player cannot afford one. None on Site B missions.
bool AFossilHuntDialog::OnBuyTeam()
{
    if (g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1))
    {
        return false;
    }
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    bool parkNotOpen = AParkManager::GetParkManager()->GetParkState() == 0;
    int money = AParkManager::GetPlayerInfo()->m_iMoney;
    int cost;
    bool isAvailable;
    GetCostForNextTeam(cost, isAvailable);
    bool askToBuy = false;
    Toshi::TLString title;
    Toshi::TLString message;
    if (parkNotOpen)
    {
        title = locale->Get(0x380B);
        message = locale->Get(0x3814);
    }
    else if (isAvailable)
    {
        title = locale->Get(0x380B);
        message = locale->Get(0x3815);
    }
    else if (money >= cost)
    {
        title = locale->Get(0x380A);
        message = ALocale::FormatTags(0x3813, PPropertyValue(cost));
        askToBuy = true;
    }
    else
    {
        title = locale->Get(0x380C);
        message = ALocale::FormatTags(0x3816, PPropertyValue(cost));
    }
    AMessagePopupState* popup;
    if (askToBuy)
    {
        popup = new AMessagePopupState(title, message, true, static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
            static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    }
    else
    {
        popup = new AMessagePopupState(title, message, true, static_cast<AGUICommands::eSimJPCommandEnum>(3),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    }
    if (askToBuy)
    {
        m_oResponseListener.Connect(&popup->m_oResponseEmitter, this, OnBuyTeamResponse, 0);
    }
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    return true;
}

// Enters the selected hunting ground if it is unlocked. Otherwise asks whether to unlock it: a ground of its own costs
// money (only once the park is open), a ground of a set is the player's free choice while the set waits for one.
bool AFossilHuntDialog::OnZoomWorldMap()
{
    bool siteB = g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1);
    AFossilHuntGround* ground = static_cast<AFossilHuntGround*>(m_pWorldMap->GetSelectedRegion());
    if (ground == 0)
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
    }
    else if (ground->CanEnter())
    {
        if (!siteB)
        {
            ASoundManager::GetInstance()->PlaySound(6);
            SelectDigSite(static_cast<AFossilHuntDigSite*>(ground->GetDigSites().Head()));
        }
    }
    else if (ground->IsEnabled())
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        m_pWorldMap->SetFixedSelectedRegion(true);
        AFossilHuntManager* manager = AParkManager::GetFossilHuntManager();
        bool parkNotOpen = AParkManager::GetParkManager()->GetParkState() == 0;
        int cost = ground->GetUnlockCost();
        int money = AParkManager::GetPlayerInfo()->m_iMoney;
        bool askToUnlock = false;
        Toshi::TLString title;
        Toshi::TLString message;
        if (!ground->IsLinkedToGroundSet())
        {
            if (parkNotOpen)
            {
                title = locale->Get(0x380B);
                message = locale->Get(0x380F);
            }
            else if (money >= cost)
            {
                title = locale->Get(0x380A);
                message = ALocale::FormatTags(0x380D, PPropertyValue(cost), PPropertyValue(money));
                askToUnlock = true;
            }
            else
            {
                title = locale->Get(0x380C);
                message = ALocale::FormatTags(0x380E, PPropertyValue(cost), PPropertyValue(money));
            }
        }
        else
        {
            switch (manager->FindHuntingGroundSetForGround(ground)->GetStatus())
            {
            case 1:
                title = locale->Get(0x380B);
                message = locale->Get(0x3812);
                break;
            case 2:
            {
                title = locale->Get(0x380A);
                PPropertyValue name(ground->GetTitle());
                if (siteB)
                {
                    message = ALocale::FormatTags(0x3811, name);
                }
                else
                {
                    message = ALocale::FormatTags(0x3810, name);
                }
                askToUnlock = true;
                break;
            }
            }
        }
        AMessagePopupState* popup;
        if (askToUnlock)
        {
            popup = new AMessagePopupState(title, message, true, static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
                static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        }
        else
        {
            popup = new AMessagePopupState(title, message, true, static_cast<AGUICommands::eSimJPCommandEnum>(3),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        }
        if (askToUnlock)
        {
            m_oResponseListener.Connect(&popup->m_oResponseEmitter, this, OnUnlockGroundResponse, 0);
        }
        else
        {
            m_oResponseListener.Connect(&popup->m_oResponseEmitter, this, OnUnlockGroundDisallowedResponse, 0);
        }
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(popup);
    }
    else
    {
        g_oTheApp.GetRootTask()->GetSoundSystem()->PlaySound(0xB);
    }
    return true;
}
