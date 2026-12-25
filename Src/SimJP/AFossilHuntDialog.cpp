// AFossilHuntDialog
#include "ADialogClasses.h"
#include "TNewDelete.h"
#include "PPropertyValue.h"
#include "AFossilHuntGroundMap.h"
#include "ADinopediaDNADialog.h"
#include "ADinopediaState.h"
#include "AMissionController.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "AApplication.h"

extern AApplication g_oTheApp;

AFossilHuntGround* AFossilHuntDialog::sm_pCurrentGround;

bool AFossilHuntDialog::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0x6C:
        OnZoomWorldMap();
        return true;
    case 4:
    case 5:
    case 6:
    case 0x26:
    case 0x6D:
        if (m_pGroundMap->IsVisible())
        {
            OnZoomGroundMap();
            return true;
        }
        break;
    case 0x3D:
        g_oTheApp.GetRootTask()->GetRootStateController()->GetCurrentGameState().TransferControl(
            new ADinopediaState(&ADinopediaDNADialog::m_sClass, m_unk84->GetParameter(0).GetTLString()));
    case 0x6A:
        static_cast<AFossilHuntGroundMap*>(m_pGroundMap)->OnAddTeam();
        return true;
    case 0x6B:
        static_cast<AFossilHuntGroundMap*>(m_pGroundMap)->OnRemoveTeam();
        return true;
    case 0x6E:
        if (!g_oTheApp.GetRootTask()->GetMissionController()->IsMissionSiteB(-1))
        {
            OnBuyTeam();
        }
        return true;
    }
    return AGameDialog::ProcessCommand(command, widget);
}
