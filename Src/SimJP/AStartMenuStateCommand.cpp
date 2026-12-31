// AStartMenuState: what the items of the menu do.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStartMenuState.h"
#include "ADialogClasses.h"
#include "AGUIMenuItem.h"
#include "AGUISystem.h"
#include "ALoadSaveState.h"
#include "AModalDialogState.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Loading and leaving ask first, since both throw the running park away
void AStartMenuState::DoMenuCommand(AGUIMenuItem* item)
{
    AGUISystem::GetGUISystem();
    Toshi::TLString label = item->GetParameterValues()->GetTLString();
    Toshi::TSystem::GetCStringPool();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (item == m_pLoadGameItem)
    {
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x140F), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), false, static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        m_oLoadGameListener.Connect(&popup->m_oResponseEmitter, this, OnLoadGameResponse, 0);
        TransferControl(popup);
    }
    else if (item == m_pSaveGameItem)
    {
        m_pParent->TransferControl(ALoadSaveState::CreateState(0xE));
    }
    else if (item == m_pLeaveParkItem)
    {
        AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x140E), static_cast<AGUICommands::eSimJPCommandEnum>(0x13), false, static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
                                                           static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
        m_oLeaveParkListener.Connect(&popup->m_oResponseEmitter, this, OnLeaveParkResponse, 0);
        TransferControl(popup);
    }
    else if (item == m_pOptionsItem)
    {
        TransferControl(new AModalDialogState(&AWindowsOptionsDialog::m_sClass));
    }
    else
    {
        RemoveSelf();
    }
}
