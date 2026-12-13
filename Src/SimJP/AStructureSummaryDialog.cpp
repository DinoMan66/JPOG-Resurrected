// AStructureSummaryDialog: the dialog that summarises a structure.
#include "AStructureSummaryDialog.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AStructureSummaryDialog)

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
    if (building->m_uiUnitFlags & 0x10000)
        return false;
    return building->m_eBuildingType != static_cast<AUnitBuilding::BuildingType>(1);
}
