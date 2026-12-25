// AFossilHuntDialog: changing between the maps; calls the functions of AFossilHuntDialogView.cpp out of line.
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "ADNAManager.h"
#include "ADinoList.h"
#include "AApplication.h"
#include "AFossilHuntDigSite.h"
#include "AFossilHuntGround.h"
#include "AFossilHuntGroundSet.h"
#include "AFossilHuntManager.h"
#include "AFossilHuntRegionMap.h"
#include "AMissionController.h"
#include "AParkManager.h"
#include "APlayerInfo.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ASoundManager.h"

extern AApplication g_oTheApp;

bool AFossilHuntDialog::OnZoomGroundMap()
{
    AFossilHuntDigSite* digSite = static_cast<AFossilHuntDigSite*>(m_pGroundMap->GetSelectedRegion());
    AFossilHuntGround* ground = 0;
    if (digSite != 0)
    {
        ground = digSite->GetHuntGround();
    }
    m_pWorldMap->SetFixedSelectedRegion(false);
    SelectHuntingGround(ground);
    ASoundManager::GetInstance()->PlaySound(2);
    return true;
}

// The answer to whether the selected hunting ground should be unlocked. A ground of a set is the player's choice and
// costs nothing.
bool AFossilHuntDialog::OnUnlockGroundResponse(AFossilHuntDialog* dialog, AMessagePopupState* state, AMessagePopupState::ResponseEvent* event)
{
    dialog->m_pWorldMap->SetFixedSelectedRegion(false);
    if (event->m_eCommand == 0x12)
    {
        AFossilHuntManager* fossilHuntManager = AParkManager::GetFossilHuntManager();
        AFossilHuntGround* ground = static_cast<AFossilHuntGround*>(dialog->m_pWorldMap->GetSelectedRegion());
        ground->UnlockGround();
        if (ground->IsLinkedToGroundSet())
        {
            fossilHuntManager->FindHuntingGroundSetForGround(ground)->UserChosen(ground);
            if (g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1))
            {
                AParkManager::GetDNAManager()->GetDinoList()->CheatGiveValidFullDNA();
            }
            dialog->SelectHuntingGround(ground);
            ARootState& gameState = g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState();
            Toshi::TLString hint = gameState.GetHUDState().GetHintMessage();
            gameState.GetParent()->GetHUDState().SetHintMessage(hint, 0.0f);
        }
        else
        {
            AParkManager::GetPlayerInfo()->HaveCost(ground->GetUnlockCost(), static_cast<APlayerInfo::MoneyType>(6));
            dialog->OnZoomWorldMap();
        }
    }
    return false;
}
