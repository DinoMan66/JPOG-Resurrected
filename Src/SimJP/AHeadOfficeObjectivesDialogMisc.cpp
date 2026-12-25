// AHeadOfficeObjectivesDialog: the list is made anew each time.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "PGUITableBox.h"
#include "AMissionController.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TGUITextureSection.h"

bool AHeadOfficeObjectivesDialog::OnActivate()
{
    RegenerateObjectives();
    m_pTable->RequestFocus();
    return AFullScreenDialog::OnActivate();
}

const int AHeadOfficeObjectivesDialog::RowData::ms_aiParameterCounts[2] = { 1, 1 };

void AHeadOfficeObjectivesDialog::RegenerateObjectives()
{
    m_pTable->RemoveAllItems();
    AMissionController* missionController = AMissionController::GetInstance();
    int numObjectives = missionController->GetObjectiveCount();
    for (int i = 0; i < numObjectives; i++)
    {
        Toshi::TGUITextureSection* texture;
        if (missionController->IsObjectiveComplete(i))
        {
            texture = m_pCompleteTexture;
        }
        else
        {
            texture = m_pIncompleteTexture;
        }
        RowData* row = new RowData(i);
        PPropertyValue** values = row->GetParameterValues();
        *values[0] = texture;
        values[1]->SetTLString(missionController->GetObjectiveName(i));
        m_pTable->AddItem(row);
    }
    m_pTable->RefreshItemList();
}
