// ADinoSummaryDialog: going to a dinosaur of the selected species.
#include "ADialogClasses.h"
#include "ADefaultState.h"
#include "ADinoInfo.h"
#include "AApplication.h"
#include "ARootState.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASelectState.h"
#include "AUnit.h"
#include "AUnitManager.h"
#include "PGUIRowData.h"
#include "PGUITableBox.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool ADinoSummaryDialog::OnGotoAction()
{
    RowData* row = static_cast<RowData*>(m_pTable->GetSelectedItem());
    if (row != 0)
    {
        AUnitFactoryUnitType* type = row->m_pDinoInfo->m_pUnitTypeInfo;
        Toshi::TNodeList<AUnit>& units = AUnitManager::GetUnitManager()->GetUnitList();
        for (Toshi::TNodeList<AUnit>::Iterator it = units.Begin(); it != Toshi::TNodeList<AUnit>::Iterator(units.End()); ++it)
        {
            if (!it->IsDying() && it->IsDinosaur() == true && type == it->GetTypeInfo())
            {
                Toshi::TManagedPtr<AUnitProxy> unit = it->m_oProxy;
                g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().ReturnToState(ADefaultState::m_sClass);
                ARootState& state = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
                state.TransferControl(new ASelectState(unit));
                return true;
            }
        }
    }
    return true;
}
