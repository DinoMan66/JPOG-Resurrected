// ARootState::ProcessCommand: the commands that every state knows.
#include "ARootState.h"
#include "AApplication.h"
#include "ADefaultState.h"
#include "ADialogClasses.h"
#include "AFeatureInfo.h"
#include "AGameMenuState.h"
#include "AModalDialogState.h"
#include "AParkEventSystem.h"
#include "APathLayingState.h"
#include "ARootTask.h"
#include "AStateClasses.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// During a game the commands that open a dialog or a mode do so from the default state, when the mission has the feature.
bool ARootState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (g_oTheApp.GetRootTask()->GetGameController() != 0)
    {
        if (command == 0xA)
        {
            static Toshi::TPCString s_sBuild = Toshi::TSystem::GetCStringPool()->Get("Build");
            static Toshi::TPCString s_sBuildMenu = Toshi::TSystem::GetCStringPool()->Get("ParkManager_Build");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sBuild))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AGameMenuState(s_sBuildMenu));
            }
            return true;
        }
        else if (command == 0x29)
        {
            static Toshi::TPCString s_sPath = Toshi::TSystem::GetCStringPool()->Get("Path");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sPath))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new APathLayingState(static_cast<ARoadPoint*>(0)));
            }
            return true;
        }
        else if (command == 0x61)
        {
            static Toshi::TPCString s_sResearch = Toshi::TSystem::GetCStringPool()->Get("AResearchDialog");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sResearch))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AModalDialogState(&AResearchDialog::m_sClass));
            }
            return true;
        }
        else if (command == 0x69)
        {
            static Toshi::TPCString s_sFossilHunt = Toshi::TSystem::GetCStringPool()->Get("AFossilHuntDialog");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sFossilHunt))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AModalDialogState(&AFossilHuntDialog::m_sClass));
            }
            return true;
        }
        else if (command == 0x68)
        {
            static Toshi::TPCString s_sDNAInventory = Toshi::TSystem::GetCStringPool()->Get("ADNAInventoryDialog");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sDNAInventory))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AModalDialogState(&ADNAInventoryDialog::m_sClass));
            }
            return true;
        }
        else if (command == 0x2A)
        {
            static Toshi::TPCString s_sFossilMarket = Toshi::TSystem::GetCStringPool()->Get("AFossilMarketDialog");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sFossilMarket))
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AModalDialogState(&AFossilMarketDialog::m_sClass));
            }
            return true;
        }
        else if (command == 0x8)
        {
            static Toshi::TPCString s_sMail = Toshi::TSystem::GetCStringPool()->Get("Mail");
            if (g_oTheApp.GetRootTask()->GetFeatureInfo()->IsFeatureAvailable(s_sMail) &&
                !AParkEventSystem::GetParkEventSystem()->IsFolderSetEmpty())
            {
                ReturnToState(ADefaultState::m_sClass)->TransferControl(new AMailReadingState());
            }
            return true;
        }
    }
    if ((command == 4 || command == 5 || command == 6) && m_bAllowExit)
    {
        RemoveSelf();
        return true;
    }
    return false;
}
