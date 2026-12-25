// AStructureSummaryDialog: the dialog that summarises a structure.
#include "AStructureSummaryDialog.h"
#include "TSystem.h"
#include "PGUITableBox.h"
#include "PGUIDialog.h"
#include "AGUISystem.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AStructureSummaryDialog)

int AStructureSummaryDialog::GetNumColumns()
{
    return 4;
}

bool AStructureSummaryDialog::OnInfoAction()
{
    return true;
}

void AStructureSummaryDialog::UpdateFields()
{
    AGameDialog::UpdateFields();
}

bool AStructureSummaryDialog::ShowBuilding(AUnitBuilding* building)
{
    return (building->m_uiUnitFlags & 0x10000) ? false
        : building->m_eBuildingType != static_cast<AUnitBuilding::BuildingType>(1) ? true : false;
}

void AStructureSummaryDialog::Initialise()
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    AGUISystem::GetGUISystem();
    m_unk9C = 0;
    m_pTable = static_cast<PGUITableBox*>(m_pDialog->FindNamedChild(pool->Get("Table")));
    m_oRowChangeListener.Connect(m_pTable->GetRowChangeEmitter(), this, OnRowChange, 0);
    m_oRowSelectListener.Connect(m_pTable->GetRowSelectEmitter(), this, OnRowSelect, 0);
    m_pTable->SetHoverSelectMode(true);
    m_pInfoAction = AGUIInputContext::AddWidgetAction(m_pTable, 0x20020, static_cast<AGUICommands::eSimJPCommandEnum>(0x92));
    m_pGotoAction = AGUIInputContext::AddWidgetAction(m_pTable, 0x1000B, static_cast<AGUICommands::eSimJPCommandEnum>(0x92));
    m_pTable->RequestFocus();
}
