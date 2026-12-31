// AStructureSummaryDialog: a table of the buildings.
#include "AStructureSummaryDialog.h"
#include "AGUISystem.h"
#include "PGUITableBox.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"
#include "TGUIWidgetAction.h"
#include "TNewDelete.h"
#include "TSortedArray.h"
#include "TSystem.h"

AStructureSummaryDialog::AStructureSummaryDialog()
    : AGameDialog("AStructureSummaryDialog", static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}

AStructureSummaryDialog::AStructureSummaryDialog(const char* name)
    : AGameDialog(name, static_cast<AGUISystem::DialogLocation>(2), static_cast<AGUIGameHUD::HUDComponents>(0x4604B))
{
    Initialise();
}

bool AStructureSummaryDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x92:
        OnGotoAction();
        return true;
    default:
        return AGameDialog::ProcessCommand(command, widget);
    }
}

// The order of the table: by the name of the type, then by the number of the building.  name: guess
class ABuildingSorter
{
public:
    static int Compare(AUnitBuilding* const& a, AUnitBuilding* const& b)
    {
        int order = 0;
        if (a->GetTypeInfo() != b->GetTypeInfo())
        {
            order = Toshi::TSystem::StringCompare(a->GetTypeInfo()->GetScreenName().GetLocalisedString(), b->GetTypeInfo()->GetScreenName().GetLocalisedString(), -1);
        }
        if (order == 0)
        {
            order = a->GetUnitCountIdentifier() - b->GetUnitCountIdentifier();
        }
        return order;
    }
};

// Fills the table again and selects the building that was selected before.
void AStructureSummaryDialog::RefreshTable()
{
    RowData* selectedRow = static_cast<RowData*>(m_pTable->GetSelectedItem());
    AUnit* selectedUnit = selectedRow != 0 ? selectedRow->f579540() : 0;
    RowData* newSelection = 0;
    m_pTable->RemoveAllItems();
    Toshi::TSortedArray<AUnitBuilding*, ABuildingSorter> buildings(10);
    buildings.SetCount(300);
    buildings.SetCount(0);
    AUnitManager* unitManager = AUnitManager::GetUnitManager();
    for (Toshi::TNodeList<AUnit>::Iterator it = unitManager->GetUnitList().Begin(); it != unitManager->GetUnitList().End(); ++it)
    {
        AUnitBuilding* building = static_cast<AUnitBuilding*>(it.Get());
        if (!building->IsDying() && building->IsBuilding() == true && ShowBuilding(building))
        {
            buildings.Add(building);
        }
    }
    GetNumColumns();
    int count = buildings.Count();
    for (int i = 0; i < count; i++)
    {
        AUnitBuilding* building = buildings[i];
        RowData* row = CreateRowData(building);
        m_pTable->AddItem(row);
        if (selectedUnit == building)
        {
            newSelection = row;
        }
    }
    m_pTable->RefreshItemList();
    if (newSelection != 0)
    {
        m_pTable->SelectItem(newSelection);
    }
    m_pGotoAction->SetEnabled(count > 0);
}
