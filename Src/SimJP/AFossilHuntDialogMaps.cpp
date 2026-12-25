// AFossilHuntDialog: the map of the world and the map of one ground.
#include "ADialogClasses.h"
#include "AFossilHuntRegionMap.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntRegion.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ARootStateController.h"
#include "ARootState.h"

bool AFossilHuntDialog::OnUnlockGroundDisallowedResponse(AFossilHuntDialog* dialog, AMessagePopupState*, AMessagePopupState::ResponseEvent*)
{
    dialog->m_pWorldMap->SetFixedSelectedRegion(false);
    return false;
}

bool AFossilHuntDialog::OnButtonBackAction(AFossilHuntDialog* dialog, PGUIPushButton*, Toshi::TGUIActionEvent*)
{
    if (dialog->m_pGroundMap->IsVisible())
    {
        dialog->SelectHuntingGround(0);
    }
    else if (dialog->m_pWorldMap->IsVisible())
    {
        g_oApplication.GetRootTask()->GetRootStateController()->GetCurrentGameState().RemoveSelf();
    }
    return true;
}
