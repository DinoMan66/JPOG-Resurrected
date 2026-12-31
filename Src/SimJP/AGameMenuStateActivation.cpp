// AGameMenuState: constructors, the preview of the selected building and the question about the emergency mode.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AGameMenuState.h"
#include "PPropertyValue.h"
#include "TLightingNode.h"
#include "AGUIRenderObject.h"
#include "AGUIRenderClasses.h"
#include "AUnitFactoryUnitType.h"
#include "APlayerInfo.h"
#include "AWeatherManager.h"
#include "AWallManager.h"
#include "ALocale.h"
#include "TSystem.h"
#include "AUnitManager.h"
#include "AParkInfo.h"
#include "AGUIMenuItem.h"
#include "AFeatureInfo.h"
#include "AApplication.h"
#include "ABuildPreviewPopup.h"
#include "AGUISystem.h"
#include "AParkManager.h"
#include "ARootTask.h"
#include "PGUIDialog.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;
extern int g_8c54fc;        // what one piece of road costs

AGameMenuState::AGameMenuState() : AMenuState(static_cast<AGUISystem::Menu>(0)), m_unkB0(0.0f)
{
    m_pBuildPreviewPopup = static_cast<ABuildPreviewPopup*>(g_oTheApp.GetRootTask()->GetGUISystem()->GetCachedGameDialog(&ABuildPreviewPopup::m_sClass));
}

AGameMenuState::AGameMenuState(const Toshi::TPCString& menu) : AMenuState(menu)
{
    m_pBuildPreviewPopup = static_cast<ABuildPreviewPopup*>(g_oTheApp.GetRootTask()->GetGUISystem()->GetCachedGameDialog(&ABuildPreviewPopup::m_sClass));
}

// Shows the menu entries that fit the park: go to or build the entrance, emergency mode on or off, and the
// helicopter and jeep entries when the park has such a unit and the feature is open.
void AGameMenuState::OnInsertion()
{
    AMenuState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(m_oHUDState.GetHUD() | 1));
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    // The GUI system, the root task and the locale are fetched here and not used.
    g_oTheApp.GetRootTask()->GetGUISystem();
    g_oTheApp.GetRootTask();
    Toshi::TSystem::GetLocale();
    static Toshi::TPCString s_oGotoParkEntrance = pool->Get("GotoParkEntrance");
    static Toshi::TPCString s_oGotoChopper = pool->Get("GotoChopper");
    static Toshi::TPCString s_oGotoSafari = pool->Get("GotoSafari");
    static Toshi::TPCString s_oBuildParkEntrance = pool->Get("BuildParkEntrance");
    static Toshi::TPCString s_oEmergencyOn = pool->Get("EmergencyOn");
    static Toshi::TPCString s_oEmergencyOff = pool->Get("EmergencyOff");

    AGUIMenuItem* gotoEntrance = m_pMenuItem->FindChildItem(s_oGotoParkEntrance, false);
    AGUIMenuItem* buildEntrance = m_pMenuItem->FindChildItem(s_oBuildParkEntrance, false);
    AGUIMenuItem* gotoChopper = m_pMenuItem->FindChildItem(s_oGotoChopper, false);
    AGUIMenuItem* gotoSafari = m_pMenuItem->FindChildItem(s_oGotoSafari, false);
    AGUIMenuItem* emergencyOn = m_pMenuItem->FindChildItem(s_oEmergencyOn, false);
    AGUIMenuItem* emergencyOff = m_pMenuItem->FindChildItem(s_oEmergencyOff, false);

    // Bit 2 of an item's state shows it, bit 0 lets it be chosen.
    if (gotoEntrance != 0 && buildEntrance != 0)
    {
        if (AParkManager::GetParkInfo()->GetNumParkEntrances() == 0)
        {
            gotoEntrance->RemoveState(4);
            buildEntrance->AddState(4);
        }
        else
        {
            gotoEntrance->AddState(4);
            buildEntrance->RemoveState(4);
        }
    }
    if (emergencyOff != 0 && emergencyOn != 0)
    {
        AParkManager* park = AParkManager::GetParkManager();
        bool emergency = park->IsEmergencyMode();
        if (emergency)
        {
            emergencyOff->AddState(4);
        }
        else
        {
            emergencyOff->RemoveState(4);
        }
        if (!emergency)
        {
            emergencyOn->AddState(4);
        }
        else
        {
            emergencyOn->RemoveState(4);
        }
        bool canToggle = park->GetParkState() != park->GetToggleParkEmergencyState();
        if (canToggle)
        {
            emergencyOff->AddState(1);
        }
        else
        {
            emergencyOff->RemoveState(1);
        }
        if (canToggle)
        {
            emergencyOn->AddState(1);
        }
        else
        {
            emergencyOn->RemoveState(1);
        }
    }

    AUnitManager* units = AUnitManager::GetUnitManager();
    Toshi::TNodeList<AUnit>::Iterator it(0);
    AFeatureInfo* features = g_oTheApp.GetRootTask()->GetFeatureInfo();
    if (gotoChopper != 0)
    {
        it = units->GetUnitList().Begin();
        AUnitFactoryUnitType* type = units->GetUnitType("rgrcopt");
        if (units->FindUnitOfType(type, it) != 0 && features->IsFeatureAvailable(s_oGotoChopper))
        {
            gotoChopper->AddState(1);
        }
        else
        {
            gotoChopper->RemoveState(1);
        }
    }
    // The jeep entry asks for the same feature as the helicopter entry.
    if (gotoSafari != 0)
    {
        it = units->GetUnitList().Begin();
        AUnitFactoryUnitType* type = units->GetUnitType("jeep");
        if (units->FindUnitOfType(type, it) != 0 && features->IsFeatureAvailable(s_oGotoChopper))
        {
            gotoSafari->AddState(1);
        }
        else
        {
            gotoSafari->RemoveState(1);
        }
    }
}

void AGameMenuState::OnActivate()
{
    AMenuState::OnActivate();
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    guiSystem->GetMenu();
    guiSystem->AddDialog(m_pBuildPreviewPopup->GetGUIDialog());
    m_pBuildPreviewPopup->GetGUIDialog()->SetVisible(false);
}

void AGameMenuState::OnDeactivate()
{
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::TLString noHint;
    m_oHUDState.SetHintMessage(noHint, 0.0f);
    guiSystem->RemoveDialog(m_pBuildPreviewPopup->GetGUIDialog());
    AMenuState::OnDeactivate();
}

// While the preview shows, a building can only be chosen when it is available.
bool AGameMenuState::DoMenuPreCommand(AGUIMenuItem* item)
{
    if (!m_pBuildPreviewPopup->GetGUIDialog()->IsVisible() || m_bCanBuild == true)
    {
        return true;
    }
    return false;
}

bool AGameMenuState::OnEmergencyModeResponse(AGameMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        AParkManager::GetParkManager()->ToggleParkEmergencyMode();
    }
    state->RemoveSelf();
    return false;
}

// Asks first; when the mode cannot be changed now, the popup only says why.
bool AGameMenuState::ToggleEmergencyMode()
{
    Toshi::TLString heading;
    Toshi::TLString message;
    Toshi::TLString hint;
    AGUICommands::eSimJPCommandEnum command1;
    AGUICommands::eSimJPCommandEnum command2;
    bool pauseGame;
    if (AParkManager::GetParkManager()->GetToggleParkEmergencyInfo(heading, message, hint))
    {
        command1 = static_cast<AGUICommands::eSimJPCommandEnum>(0x12);
        command2 = static_cast<AGUICommands::eSimJPCommandEnum>(0x13);
        pauseGame = false;
    }
    else
    {
        command1 = static_cast<AGUICommands::eSimJPCommandEnum>(0);
        command2 = static_cast<AGUICommands::eSimJPCommandEnum>(5);
        pauseGame = true;
    }
    AMessagePopupState* popup = new AMessagePopupState(heading, message, pauseGame, command1, command2,
                                                       static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                                       false, 60.0f);
    if (!pauseGame)
    {
        m_oEmergencyModeListener.Connect(&popup->m_oResponseEmitter, this, OnEmergencyModeResponse, 0);
    }
    TransferControl(popup);
    return true;
}

// Shows what the building under the menu entry costs, how many of the kind are built and allowed, and whether it can be built
// now; the preview is tinted red when it cannot.
void AGameMenuState::UpdateStatus(AGUIMenuItem* item)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TSystem::GetCStringPool();
    Toshi::TPCString command = item->GetCommand();
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(command);
    if (type == 0)
    {
        return;
    }

    int cost = 0;
    if (Toshi::TSystem::StringCompare(type->GetName(), "road", -1) == 0)
    {
        cost = g_8c54fc;
    }
    else
    {
        type->GetUnitAttribute(cost, "BuildCost", "Traits");
    }
    Toshi::TLString help;
    type->GetUnitAttribute(help, "Help", "Unit");
    ALocale::FormatMoney(cost, m_pBuildPreviewPopup->m_pCostLabel->GetParameter(0).GetTLString().GetVolatileString());
    m_pBuildPreviewPopup->m_pHelpLabel->SetParameter(0, help);

    m_bCanBuild = true;
    Toshi::TLString reason;
    Toshi::TWString count(L"");
    if (!AParkManager::GetParkInfo()->CanBuildType(*command, reason))
    {
        m_bCanBuild = false;
    }
    else
    {
        if (cost > AParkManager::GetPlayerInfo()->GetPlayerMoney())
        {
            reason = locale->Get(0x203A);
            m_bCanBuild = false;
        }
        AWallManager* walls = AParkManager::GetWallManager();
        int built;
        int allowed;
        if (walls->GetWallSectionSize(item->GetCommand()) == 3)
        {
            built = type->GetNumUnits();
            allowed = type->m_iNumUnitsAllowed;
        }
        else
        {
            built = walls->GetWallCount();
            allowed = walls->GetNumWallsAllowed();
        }
        if (allowed > 0)
        {
            count.Format(L"%i/%i", built, allowed);
            if (built >= allowed)
            {
                reason = locale->Get(0x203C);
                m_bCanBuild = false;
            }
        }
    }
    // A wall add-on needs a wall to go on.
    AWallManager* walls = AParkManager::GetWallManager();
    if (walls->GetWallAddonType(item->GetCommand()) != 4 && walls->GetWallCount() == 0)
    {
        reason = locale->Get(0x1464);
        m_bCanBuild = false;
    }
    m_pBuildPreviewPopup->m_pCountLabel->GetParameter(0).GetTLString().GetVolatileString() = count;
    m_oHUDState.SetHintMessage(reason, 0.0f);
    if (!m_bCanBuild)
    {
        m_pBuildPreviewPopup->m_pPreviewRenderer->GetLight(0)->SetAmbientColour(1.0f, 0.0f, 0.0f);
    }
    else
    {
        Toshi::TVector3 ambient;
        AParkManager::GetWeatherManager()->GetLightAmbientStructures(static_cast<AWeatherManager::WEATHERTYPE>(0), ambient);
        m_pBuildPreviewPopup->m_pPreviewRenderer->GetLight(0)->SetAmbientColour(ambient.x, ambient.y, ambient.z);
    }
}
