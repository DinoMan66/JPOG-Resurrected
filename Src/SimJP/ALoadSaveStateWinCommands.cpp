// ALoadSaveStateWin: showing the screen and reacting to its list.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "TLString.h"
#include "TSystem.h"
#include "ASaveData.h"
#include "PGUIDialog.h"
#include "PGUIItemChangeEvent.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"

extern const unsigned short g_d138c0[];

void ALoadSaveStateWin::OnInsertion()
{
    ALoadSaveState::OnInsertion();
    m_oHUDState.SetHUD(static_cast<AGUIGameHUD::HUDComponents>(0x4008));
    m_oHUDState.SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                                   static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0));
    m_pDialog->SetPositionCenter();
}

void ALoadSaveStateWin::OnActivate()
{
    if (RefreshGameList() == 0)
    {
        m_pSelectButton->SetVisible(false);
    }
    FillGameList();
    if (m_pGameList->GetSelectedItem())
    {
        UpdateInfoPanel(static_cast<ASaveItemData*>(m_pGameList->GetSelectedItem())->m_oName);
    }
    else
    {
        UpdateInfoPanel(Toshi::TLString());
    }
    ALoadSaveState::OnActivate();
    m_pDialog->SetVisible(true);
    m_pDialog->RequestFocus();
}

bool ALoadSaveStateWin::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    if (command == 7)
    {
        HandleSelect();
    }
    else if (command == 4)
    {
        if ((GetMode() & 0x80) && (GetMode() & 0x200))
        {
            ClearMode(0x280);
            RemovePopup(false);
        }
    }
    else
    {
        return ARootState::ProcessCommand(command, widget);
    }
    return true;
}

bool __stdcall ALoadSaveStateWin::OnRowChange(ALoadSaveStateWin* state, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    if (event->m_pItem)
    {
        state->UpdateInfoPanel(static_cast<ASaveItemData*>(event->m_pItem)->m_oName);
    }
    else
    {
        state->UpdateInfoPanel(Toshi::TLString());
    }
    return true;
}

bool ALoadSaveStateWin::OnDeleteButton(ALoadSaveStateWin* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    if (!(state->m_uiMode & 0x80))
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        Toshi::TLString title;
        Toshi::TLString text;
        title = locale->Get(0x4435);
        state->DisplayPopup(title, text, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, false);
        state->m_uiMode |= 0x480;
    }
    return true;
}

void ALoadSaveStateWin::SaveGame()
{
    Toshi::TWString name;
    name = CreateSaveName();
    ASaveData saveData(false);
    if (saveData.CreateNew(Toshi::TCString("Data\\SaveGame"), Toshi::TCString(name), Toshi::TWString(g_d138c0),
                           m_bSaveAsText ? static_cast<ASaveData::SAVEFILE_TYPE>(0) : static_cast<ASaveData::SAVEFILE_TYPE>(1)) == true)
    {
        saveData.Serialise();
        RemoveSelf();
    }
}
