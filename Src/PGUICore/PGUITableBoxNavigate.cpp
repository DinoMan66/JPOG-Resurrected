// PGUITableBox: moves the choice one row up or down.
#define PGUICORE_EXPORTS
#include "PGUITableBox.h"
#include "PGUIRowData.h"
#include "PPropertyName.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TSystem.h"

// The table scrolls when the next row but one is not visible, and also when no further row can be selected
bool PGUITableBox::Navigate(Toshi::TInputInterface::InputEvent* event, int steps)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    switch (steps) {
    case -1:
        if (m_pSelectedRow != 0 && m_pSelectedRow->Prev() != 0 && m_pSelectedRow->Prev() != m_oRows.End()) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"decrement")))));
            if (m_pSelectedRow->Prev() == m_pFirstRow && m_pSelectedRow->Prev()->Prev() != 0 && m_pSelectedRow->Prev()->Prev() != m_oRows.End()) {
                SetFirstItem(m_pFirstRow->Prev());
            }
            SelectItemImpl(m_pSelectedRow->Prev());
            RefreshItemList();
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
        } else if (m_pFirstRow != 0 && m_pFirstRow->Prev() != 0 && m_pFirstRow->Prev() != m_oRows.End()) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"decrement")))));
            SetFirstItem(m_pFirstRow->Prev());
            RefreshItemList();
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"decrement_fail")))));
        }
        break;
    case 1:
        if (m_pSelectedRow != 0 && m_pSelectedRow->Next() != 0 && m_pSelectedRow->Next() != m_oRows.End()) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"increment")))));
            if (m_pSelectedRow->Next() == m_unkC4 && m_pSelectedRow->Next()->Next() != 0 && m_pSelectedRow->Next()->Next() != m_oRows.End()) {
                SetFirstItem(m_pFirstRow->Next());
            }
            SelectItemImpl(m_pSelectedRow->Next());
            RefreshItemList();
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
        } else if (m_pFirstRow != 0 && m_unkC4->Next() != 0 && m_unkC4->Next() != m_oRows.End()) {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"decrement")))));
            SetFirstItem(m_pFirstRow->Next());
            RefreshItemList();
            event->GetSource()->StartRepeat(event->GetDoodad(), 0.25f, 0.1f);
        } else {
            GetScreen()->GetAudioContext()->PlaySound(m_pInterface->GetSoundFactory()->GetSoundID(
                PPropertyName(pool->Get(Toshi::TCString(L"PGUITableBox")), pool->Get(Toshi::TCString(L"increment_fail")))));
        }
        break;
    }
    return true;
}
