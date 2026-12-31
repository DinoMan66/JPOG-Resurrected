// ADinoSummaryDialog::RefreshTable: the species of the park and the ones there is DNA of.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADinoInfo.h"
#include "ADinoList.h"
#include "ADNAManager.h"
#include "ALocale.h"
#include "AParkManager.h"
#include "PGUIRowData.h"
#include "PGUITableBox.h"
#include "PPropertyValue.h"
#include "TArray.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The columns are the name, the population, the DNA in percent and the life span, which is only known from 50 percent on.
void ADinoSummaryDialog::RefreshTable()
{
    int numColumns = m_pTable->GetColumnCount();
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    ADinoList* dinoList = AParkManager::GetDNAManager()->GetDinoList();
    RowData* selectedRow = static_cast<RowData*>(m_pTable->GetSelectedItem());
    const ADinoInfo* selectedInfo;
    if (selectedRow == 0)
    {
        selectedInfo = 0;
    }
    else
    {
        selectedInfo = selectedRow->m_pDinoInfo;
    }
    RowData* newSelection = 0;
    m_pTable->RemoveAllItems();
    m_pTable->RefreshItemList();
    Toshi::TArray<int> types(10);
    for (int i = 0; i < dinoList->GetNumDinoTypes(); i++)
    {
        const ADinoInfo* info = dinoList->GetDinoInfo(i);
        if (!info->IsSpecial() && (info->GetPopulation() > 0 || info->GetDNALevel() > 0))
        {
            types.Add(i);
        }
    }
    dinoList->SortDinoArray(types, ADinoList::DinoCompareName, 0);
    int numTypes = types.Count();
    for (int row = 0; row < numTypes; row++)
    {
        const ADinoInfo* info = dinoList->GetDinoInfo(types[row]);
        RowData* rowData = new RowData(numColumns, info);
        PPropertyValue** values = rowData->GetParameterValues();
        *values[0] = info->GetScreenName();
        *values[1] = locale->GetTemporary(Toshi::TWString().Format(L"%d", info->GetPopulation()));
        *values[2] = locale->GetTemporary(Toshi::TWString().Format(L"%d%%", info->GetAmountDNA()));
        if (!info->IsSpecial() && info->GetDNALevel() >= 50)
        {
            *values[3] = ALocale::FormatTime(info->GetLifeSpan());
        }
        else
        {
            *values[3] = locale->Get(0x1019);
        }
        m_pTable->AddItem(rowData);
        if (info == selectedInfo)
        {
            newSelection = rowData;
        }
    }
    m_pTable->RefreshItemList();
    if (newSelection != 0)
    {
        m_pTable->SelectItem(newSelection);
    }
}
