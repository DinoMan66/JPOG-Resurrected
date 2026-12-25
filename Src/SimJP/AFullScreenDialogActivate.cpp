// AFullScreenDialog: hides the park and stops the vibration while it is open.
#include "AFullScreenDialog.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AGameController.h"
#include "AMissionController.h"
#include "AVibrationManager.h"
#include "PGUIDialog.h"

extern AApplication g_oTheApp;

bool AFullScreenDialog::OnActivate()
{
    bool result = AGameDialog::OnActivate();
    if (g_oApplication.GetRootTask()->GetGameController())
    {
        g_oApplication.GetRootTask()->GetGameController()->SetParkVisible(false);
    }
    Toshi::TGUIWidget* cash = m_pDialog->FindNamedChild("PlayerCashTotal");
    if (cash)
    {
        cash->SetVisible(!g_oApplication.GetRootTask()->GetMissionController()->IsMissionSiteB(-1));
    }
    AVibrationManager* vibrationManager = AVibrationManager::ms_pVibrationManager;
    m_bVibrationWasActive = (vibrationManager->GetFlags() & 2) != 0;
    vibrationManager->Activate(false);
    return result;
}

bool AFullScreenDialog::OnDeactivate()
{
    if (g_oTheApp.GetRootTask()->GetGameController())
    {
        g_oTheApp.GetRootTask()->GetGameController()->SetParkVisible(true);
    }
    AVibrationManager::ms_pVibrationManager->Activate(m_bVibrationWasActive);
    return AGameDialog::OnDeactivate();
}
