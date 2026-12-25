// ADinoSummaryDialog: the table of the species and the hint about it.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ADNAManager.h"
#include "ADinoInfo.h"
#include "ADinopediaState.h"
#include "ADinopediaSpeciesDialog.h"
#include "AGUISystem.h"
#include "ALocale.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "PGUIRowSelectEvent.h"
#include "PGUITableBox.h"
#include "PPropertyValue.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_84f520;        // which of the three hints comes next

ADinoSummaryDialog::~ADinoSummaryDialog()
{
    m_pTable->Flush();
    m_pTable->RemoveAllItems();
    m_pGotoAction->Remove();
    delete m_pGotoAction;
    m_pInfoAction->Remove();
    delete m_pInfoAction;
}

// Shows one of three hints in turn.
bool ADinoSummaryDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    RefreshTable();
    int hintIDs[3];
    hintIDs[0] = 0x1055;
    hintIDs[1] = 0x1056;
    hintIDs[2] = 0x1057;
    Toshi::TLString hint = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hintIDs[g_84f520]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    g_84f520 = (g_84f520 + 1) % 3;
    m_oSequencingListener.Connect(AParkManager::GetDNAManager()->GetSequencingCompletedEmitter(), this, OnSequencingCompleted, 0);
    return result;
}

bool ADinoSummaryDialog::OnDeactivate()
{
    Toshi::TLString noHint;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(noHint, 0.0f);
    m_oSequencingListener.Disconnect();
    return AGameDialog::OnDeactivate();
}

void ADinoSummaryDialog::SelectSpecies(const ADinoInfo* dinoInfo)
{
    PGUITableBox* table = m_pTable;
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = table->GetItemData()->Begin(); it != table->GetItemData()->End(); ++it)
    {
        if (dinoInfo == static_cast<RowData*>(it.Get())->m_pDinoInfo)
        {
            table->SelectItem(it.Get());
            return;
        }
    }
}

// A species can only be visited while there are dinosaurs of it.
bool ADinoSummaryDialog::OnRowChange(ADinoSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowChangeEvent* event)
{
    RowData* row = static_cast<RowData*>(table->GetSelectedItem());
    if (row != 0)
    {
        row->GetParameterValues()[0]->GetTLString();
        bool hasPopulation = row->m_pDinoInfo->m_ucPopulation > 0;
        dialog->m_pGotoAction->SetEnabled(hasPopulation);
        dialog->m_pInfoAction->SetEnabled(true);
    }
    else
    {
        dialog->m_pGotoAction->SetEnabled(false);
        dialog->m_pInfoAction->SetEnabled(false);
    }
    return true;
}

bool ADinoSummaryDialog::OnRowSelect(ADinoSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event)
{
    if (event->m_pRow != 0)
    {
        AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(table);
    }
    return true;
}

// Opens the dinopedia at the selected species.
bool ADinoSummaryDialog::OnInfoAction()
{
    RowData* row = static_cast<RowData*>(m_pTable->GetSelectedItem());
    if (row != 0)
    {
        const Toshi::TLString& name = row->GetParameterValues()[0]->GetTLString();
        ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        state.TransferControl(new ADinopediaState(&ADinopediaSpeciesDialog::m_sClass, name));
    }
    return true;
}
