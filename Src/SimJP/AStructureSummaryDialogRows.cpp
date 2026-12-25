// AStructureSummaryDialog: the rows of the table and the hint about them.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AStructureSummaryDialog.h"
#include "ACommonBuildingComponent.h"
#include "AApplication.h"
#include "ADefaultState.h"
#include "AGUISystem.h"
#include "ALocale.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AUnitInfoState.h"
#include "PGUIRowSelectEvent.h"
#include "PGUITableBox.h"
#include "PPropertyValue.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;
extern int g_84f640;        // which of the two hints comes next

AStructureSummaryDialog::~AStructureSummaryDialog()
{
    m_pTable->Flush();
    m_pTable->RemoveAllItems();
    m_pInfoAction->Remove();
    delete m_pInfoAction;
    m_pGotoAction->Remove();
    delete m_pGotoAction;
}

void AStructureSummaryDialog::SelectStructure(const AUnit* unit)
{
    for (Toshi::TNodeList<PGUIRowData>::Iterator it = m_pTable->GetItemData()->Begin(); it != m_pTable->GetItemData()->End(); ++it)
    {
        if (static_cast<RowData*>(it.Get())->f579540() == unit)
        {
            m_pTable->SelectItem(it.Get());
            return;
        }
    }
}

// Shows one of two hints in turn.
bool AStructureSummaryDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    Toshi::TSystem::GetCStringPool();
    int hintIDs[2];
    hintIDs[0] = 0x1051;
    hintIDs[1] = 0x1052;
    Toshi::TLString hint = ALocale::FormatTags(Toshi::TSystem::GetLocale()->Get(hintIDs[g_84f640]));
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(hint, 0.0f);
    g_84f640 = (g_84f640 + 1) % 2;
    RefreshTable();
    return result;
}

bool AStructureSummaryDialog::OnDeactivate()
{
    Toshi::TLString noHint;
    g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().GetHUDState().SetHintMessage(noHint, 0.0f);
    return AGameDialog::OnDeactivate();
}

bool AStructureSummaryDialog::OnRowSelect(AStructureSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event)
{
    if (event->m_pRow != 0)
    {
        AGUISystem::GetGUISystem()->GetInputContext()->PopupContextMenu(table);
    }
    return true;
}

bool AStructureSummaryDialog::OnGotoAction()
{
    RowData* row = static_cast<RowData*>(m_pTable->GetSelectedItem());
    if (row != 0 && row->f579540() != 0)
    {
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().ReturnToState(ADefaultState::m_sClass);
        ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
        state.TransferControl(new AUnitInfoState(row->m_oBuilding));
    }
    return true;
}

AStructureSummaryDialog::RowData* AStructureSummaryDialog::CreateRowData(AUnitBuilding* building)
{
    int numColumns = GetNumColumns();
    Toshi::TManagedPtr<AUnitProxy> proxy = building->m_oProxy;
    RowData* row = new RowData(numColumns, proxy);
    SetRowData(building, row->GetParameterValues());
    return row;
}

// The name, the profit and the throughput of the last quarter, and the status icon. For a linked pair of buildings the
// original adds the first building's figures twice instead of the second one's.
void AStructureSummaryDialog::SetRowData(AUnitBuilding* building, PPropertyValue** values)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TWString text;
    PPropertyValue nameValue;
    PPropertyValue iconValue;
    SetBuildingName(building, *values[0]);

    ACommonBuildingComponent* component = building->GetCommonBuildingComponent();
    ACommonBuildingComponent* linkedComponent = 0;
    AUnitBuilding* linkedBuilding = building->GetLinkedBuilding();
    if (linkedBuilding != 0)
    {
        linkedComponent = linkedBuilding->GetCommonBuildingComponent();
    }

    int profit = component->GetQuarterProfit();
    if (linkedComponent != 0)
    {
        profit += component->GetQuarterProfit();
    }
    ALocale::FormatMoney(profit, text);
    *values[1] = locale->GetTemporary(text);

    int throughput = component->GetQuarterThroughput();
    if (linkedComponent != 0)
    {
        throughput += component->GetQuarterThroughput();
    }
    *values[2] = locale->GetTemporary(Toshi::TWString().Format(L"%d", throughput));

    SetBuildingStatusIcon(building, *values[3]);
}

void AStructureSummaryDialog::SetBuildingName(AUnitBuilding* building, PPropertyValue& value)
{
    value = building->GetScreenName();
}

// The buildings can only be visited while one of them is selected.
bool AStructureSummaryDialog::OnRowChange(AStructureSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowChangeEvent* event)
{
    if (table->GetSelectedItem() != 0)
    {
        dialog->m_pGotoAction->SetEnabled(true);
    }
    else
    {
        dialog->m_pGotoAction->SetEnabled(false);
    }
    return true;
}
