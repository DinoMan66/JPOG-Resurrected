// ADinopediaSpeciesListDialog: scrolls the list and highlights the entry.
#include "ADinopediaSpeciesListDialog.h"
#include "PGUIPushButton.h"
#include "ASoundManager.h"
#include "PGUIItemChangeEvent.h"
#include "PGUIListBox.h"
#include "AApplication.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIItemData.h"

extern AApplication g_oTheApp;

bool ADinopediaSpeciesListDialog::OnScrollLeft(ADinopediaSpeciesListDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_bUnk128 = 1;
    dialog->HandleLeft();
    for (int i = 0; i < NUM_ENTRIES; i++)
    {
        if (i == s_iCurHighlight)
        {
            dialog->m_apEntries[i]->SetState(0x10, true);
        }
        else
        {
            dialog->m_apEntries[i]->SetState(0x10, false);
        }
    }
    return true;
}

bool ADinopediaSpeciesListDialog::OnScrollRight(ADinopediaSpeciesListDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    dialog->m_bUnk128 = 1;
    dialog->HandleRight();
    for (int i = 0; i < NUM_ENTRIES; i++)
    {
        if (i == s_iCurHighlight)
        {
            dialog->m_apEntries[i]->SetState(0x10, true);
        }
        else
        {
            dialog->m_apEntries[i]->SetState(0x10, false);
        }
    }
    return true;
}

void ADinopediaSpeciesListDialog::HandleLeft()
{
    if (m_bUnk128 == 1)
    {
        if (s_iCurPos > 0)
        {
            s_iCurPos--;
            s_iCurNotes = s_aDinoTypes[s_iCurType][s_iCurPos];
            if (s_iCurHighlight > 0)
            {
                s_iCurHighlight--;
            }
            UpdateDinos(true);
        }
        else
        {
            ASoundManager::GetInstance()->PlaySound(0xB);
        }
        if (s_iCurPos == 0)
        {
            m_pScrollLeft->SetVisible(false);
        }
        m_pScrollRight->SetVisible(true);
    }
    else if (s_iCurType > 0)
    {
        s_iCurType--;
        s_iCurPos = 0;
        s_iCurNotes = s_aDinoTypes[s_iCurType][0];
        s_iCurHighlight = 0;
        UpdateDinos(false);
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(0xB);
    }
}

void ADinopediaSpeciesListDialog::HandleRight()
{
    if (m_bUnk128 == 1)
    {
        if (s_iCurPos < 9 && s_aDinoTypes[s_iCurType][s_iCurPos + 1] != -1)
        {
            s_iCurPos++;
            s_iCurNotes = s_aDinoTypes[s_iCurType][s_iCurPos];
            if (s_iCurHighlight < 3)
            {
                s_iCurHighlight++;
            }
            UpdateDinos(false);
        }
        else
        {
            ASoundManager::GetInstance()->PlaySound(0xB);
        }
        m_pScrollLeft->SetVisible(true);
        if (s_iCurPos == 9 || s_aDinoTypes[s_iCurType][s_iCurPos + 1] == -1)
        {
            m_pScrollRight->SetVisible(false);
        }
    }
    else if (s_iCurType < 3)
    {
        s_iCurType++;
        s_iCurPos = 0;
        s_iCurNotes = s_aDinoTypes[s_iCurType][0];
        s_iCurHighlight = 0;
        UpdateDinos(false);
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(0xB);
    }
}

bool __stdcall ADinopediaSpeciesListDialog::OnRowChange(ADinopediaSpeciesListDialog* dialog, PGUIListBox* list, Toshi::PGUIItemChangeEvent* event)
{
    ItemListData* item = static_cast<ItemListData*>(event->m_pItem);
    dialog->m_bUnk128 = 0;
    s_iCurPos = 0;
    s_iCurNotes = s_aDinoTypes[s_iCurType][0];
    s_iCurHighlight = 0;
    dialog->m_apEntries[0]->SetState(0x10, static_cast<unsigned int>(0x10));
    for (int i = 1; i < 4; i++)
    {
        dialog->m_apEntries[i]->SetState(0x10, static_cast<unsigned int>(0));
        dialog->m_apEntries[i]->SetFocused(false);
    }
    dialog->m_pScrollLeft->SetVisible(false);
    dialog->m_pScrollRight->SetVisible(true);
    if (item->m_iSlot > s_iCurSlot)
    {
        dialog->HandleRight();
    }
    else if (item->m_iSlot < s_iCurSlot)
    {
        dialog->HandleLeft();
    }
    s_iCurSlot = item->m_iSlot;
    return true;
}

void ADinopediaSpeciesListDialog::HandleDown()
{
    if (!m_bUnk128)
    {
        s_iCurPos = 0;
        s_iCurNotes = s_aDinoTypes[s_iCurType][s_iCurPos];
        s_iCurHighlight = 0;
        m_bUnk128 = true;
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetContextCommands(static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0xD));
        UpdateDinos(false);
    }
}

bool __stdcall ADinopediaSpeciesListDialog::OnDinoSelect(ADinopediaSpeciesListDialog* dialog, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    int entry = -1;
    for (int i = 0; i < NUM_ENTRIES; i++)
    {
        if (button == dialog->m_apDinoButtons[i])
        {
            entry = i;
            break;
        }
    }
    dialog->m_apDinoWidgets[entry]->RequestFocus();
    while (s_iCurHighlight < entry)
    {
        OnScrollRight(dialog, 0, 0);
    }
    while (s_iCurHighlight > entry)
    {
        OnScrollLeft(dialog, 0, 0);
    }
    return true;
}
