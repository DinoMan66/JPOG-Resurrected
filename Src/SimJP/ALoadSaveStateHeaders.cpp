// ALoadSaveState: the list of the saved games found.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ALoadSaveState.h"
#include "TNewDelete.h"
#include "AStateClasses.h"
#include "AMissionController.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TDateTime.h"
#include "TSystem.h"

ALoadSaveState::ASaveHeader* ALoadSaveState::FindSaveHeader(const Toshi::TLString& name)
{
    ASaveHeader* found = 0;
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it.IsValid(); ++it)
    {
        Toshi::TLString headerName = (*it)->GetName();
        if (headerName == name)
        {
            found = *it;
            break;
        }
    }
    return found;
}

bool ALoadSaveState::DeleteSaveHeader(const Toshi::TLString& name)
{
    for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it.IsValid(); ++it)
    {
        Toshi::TLString headerName = (*it)->GetName();
        if (headerName == name)
        {
            ASaveHeader* header = *it;
            s_oSaveHeaders.RemoveAt(it.m_index);
            delete header;
            return true;
        }
    }
    return false;
}

// A new save game is named after the park or mission and the date and time, with " 2", " 3"... added while the name is taken.
// The original also constructs and destroys a second wide string after the name is chosen, which this source leaves out.
Toshi::TWString ALoadSaveState::CreateSaveName()
{
    Toshi::TWString name;
    Toshi::TWString parkName;
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMissionController* missions = AMissionController::GetInstance();
    if (missions->IsMissionRunning())
    {
        if (missions->IsMissionAction(-1))
        {
            parkName = *locale->Get("Mission_MissionName");
        }
        else if (missions->IsMissionSiteB(-1))
        {
            parkName = *locale->Get("Mission_SiteBName");
        }
        else
        {
            parkName = *locale->Get("Mission_ExeciseName");
        }
    }
    else
    {
        parkName = *locale->Get("Mission_ParkName");
    }

    Toshi::TDateTime now;
    Toshi::TSystem::GetLocalTime(now);
    bool pm = false;
    if (now.hour >= 12 && now.hour < 24)
    {
        pm = true;
    }
    if (now.hour > 12)
    {
        now.hour -= 12;
    }
    name.Format(L"%s - %d %s %d-%02d %s", parkName.GetString(0), now.day, (*locale->Get(now.month + 0x1C1F)).GetString(0), now.hour,
                now.minute, (*(pm ? locale->Get(0x1C3A) : locale->Get(0x1C3B))).GetString(0));

    int copy = 0;
    Toshi::TWString candidate(name);
    if (FindSaveHeader(locale->GetTemporary(candidate)) != 0)
    {
        do
        {
            copy++;
            candidate.Format(L"%s %d", name.GetString(0), copy);
        } while (FindSaveHeader(locale->GetTemporary(candidate)) != 0);
        name = candidate;
    }
    return name;
}

// Lists the save games, after the entry for a new save game when the screen saves.
void ALoadSaveState::FillGameList()
{
    if (!(GetMode() & 4))
    {
        Toshi::TLString newGame = Toshi::TSystem::GetLocale()->Get(0x4C8D);
        m_pGameList->RemoveAllItems();
        if (GetMode() & 2)
        {
            ASaveItemData* item = new ASaveItemData(newGame, -1);
            item->GetParameterValues()[0] = newGame;
            m_pGameList->AddItem(item);
        }
        int index = 0;
        for (Toshi::TArray<ASaveHeader*>::Iterator it = s_oSaveHeaders.Begin(); it != Toshi::TArray<ASaveHeader*>::Iterator(&s_oSaveHeaders); ++it)
        {
            ASaveHeader* header = *it;
            ASaveItemData* item = new ASaveItemData(header->m_oName, header->m_unk28);
            item->GetParameterValues()[0] = header->m_oName;
            header->m_pItem = item;
            m_pGameList->AddItem(item);
            if ((GetMode() & 1) && index == 0)
            {
                UpdateInfoPanel(header->m_oName);
            }
            index++;
        }
        m_pGameList->RefreshItemList();
    }
}
