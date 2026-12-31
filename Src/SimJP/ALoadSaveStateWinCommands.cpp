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
#include "ALoadSaveState.h"
#include "TCString.h"
#include "TNullFile.h"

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
        Toshi::TLString text;
        Toshi::TLString title;
        text = locale->Get(0x4435);
        state->DisplayPopup(title, text, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, false);
        state->m_uiMode |= 0x480;
    }
    return true;
}

// The entry for a new save game (text 0x4C8D) is not a file. A save game is the .sav file and the backups .s00 to .s02.
void ALoadSaveStateWin::DeleteGame()
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    if (m_oText != locale->Get(0x4C8D))
    {
        ASaveHeader* header = FindSaveHeader(m_oText);
        if (header != 0)
        {
            Toshi::TCString path("Data\\SaveGame\\");
            path.Concat(Toshi::TCString((*m_oText).GetString(0)), -1);
            Toshi::TCString file(path);
            file.Concat(".sav", -1);
            m_pFileSystem->RemoveFile(file);
            file = path;
            file.Concat(".s00", -1);
            m_pFileSystem->RemoveFile(file);
            file = path;
            file.Concat(".s01", -1);
            m_pFileSystem->RemoveFile(file);
            file = path;
            file.Concat(".s02", -1);
            m_pFileSystem->RemoveFile(file);
            PGUIItemData* item = header->m_pItem;
            DeleteSaveHeader(m_oText);
            PGUIListBox* gameList = m_pGameList;
            gameList->RemoveItemImpl(item);
            gameList->RefreshItemList();
        }
    }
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

// The first select asks whether to save; the second saves, after asking before it overwrites a save game.
void ALoadSaveStateWin::HandleSelect()
{
    if (!(GetMode() & 0x20) && (GetMode() & 1))
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        Toshi::TLString text;
        Toshi::TLString title;
        text = locale->Get(0x4432);
        SetMode(0x20);
        DisplayPopup(title, text, static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0),
                     static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, false);
    }
    else if (GetMode() & 2)
    {
        Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
        m_pFileSystem->MakeDirectory(Toshi::TCString("Data\\SaveGame"));
        Toshi::TLString text;
        Toshi::TLString title;
        if (m_oText != locale->Get(0x4C8D))
        {
            text = locale->Get(0x4431);
            DisplayPopup(title, text, static_cast<AGUICommands::eSimJPCommandEnum>(0x12), static_cast<AGUICommands::eSimJPCommandEnum>(0x13),
                         static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), false, false);
            SetMode(0x280);
        }
        else
        {
            SaveGame();
        }
    }
}
