// ADinopediaSpeciesListDialog: the page comes up and goes away.
#include "ADinopediaSpeciesListDialog.h"
#include "AApplication.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIItemChangeEvent.h"
#include "PGUIListBox.h"
#include "PGUIButton.h"
#include "PGUIDialog.h"
#include "PGUIPushButton.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

ADinopediaSpeciesListDialog::~ADinopediaSpeciesListDialog()
{
    UnloadNotes();
    m_pListBox->DeleteItemList();
    m_pListBox->RemoveAllItems();
    delete[] m_apDialogClasses;
}

bool ADinopediaSpeciesListDialog::OnActivate()
{
    LoadNotes();
    UpdateDinos(false);
    PGUIListBox* listBox = m_pListBox;
    PGUIItemData* item = listBox->GetItemData()->Head();
    for (int i = 0; i < s_iCurType; i++)
    {
        item = item->Next();
    }
    listBox->SelectItem(item);
    listBox->RefreshItemList();
    ConnectPushButton(m_oScrollLeftListener, m_pDialog, "ScrollLeft", this, OnScrollLeft);
    ConnectPushButton(m_oScrollRightListener, m_pDialog, "ScrollRight", this, OnScrollRight);
    if (m_bUnk128 == true)
    {
        m_apDinoWidgets[s_iCurHighlight]->RequestFocus();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetContextCommands(
            static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0xB), static_cast<AGUICommands::eSimJPCommandEnum>(0xD));
    }
    else
    {
        m_pListBox->RequestFocus();
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetContextCommands(
            static_cast<AGUICommands::eSimJPCommandEnum>(5), static_cast<AGUICommands::eSimJPCommandEnum>(0),
            static_cast<AGUICommands::eSimJPCommandEnum>(0), static_cast<AGUICommands::eSimJPCommandEnum>(0xD));
    }
    ConnectPushButton(m_oMoreListener, m_pDialog, "More", this, OnMoreAction);
    m_oRowChangeListener.Connect(m_pListBox->GetItemChangeEmitter(), this, OnRowChange, 0);
    for (int entry = 0; entry < NUM_ENTRIES; entry++)
    {
        m_oDinoListeners.Connect(&m_apDinoButtons[entry]->m_oActionEmitter);
    }
    return true;
}

bool ADinopediaSpeciesListDialog::OnDeactivate()
{
    UnloadNotes();
    m_oScrollLeftListener.Disconnect();
    m_oScrollRightListener.Disconnect();
    m_oDinoListeners.Disconnect();
    m_oMoreListener.Disconnect();
    m_oRowChangeListener.Disconnect();
    return true;
}
