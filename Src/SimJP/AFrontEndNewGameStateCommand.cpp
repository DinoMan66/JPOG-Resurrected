// AFrontEndNewGameState: the commands of its menu. Apart from GenerateTerrain, which it calls out of line.
#include "ASimJPTerrainPreview.h"
#include "AParkManager.h"
#include "ADefaultState.h"
#include "ACamera.h"
#include "ACameraManager.h"
#include "AMissionController.h"
#include "AGameController.h"
#include "ASoundManager.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AFrontEndNewGameState.h"
#include "TNewDelete.h"
#include "ASimJPHeightField.h"
#include "ATreeManager.h"

extern AApplication g_oTheApp;

bool AFrontEndNewGameState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 0xF:
        ASoundManager::GetInstance()->PlaySound(0xC);
        m_uiSeed = g_oTheApp.GetRootTask()->GetRandom().GetInt();
        m_pTerrainPreview->SetSeed(m_uiSeed);
        GenerateTerrain();
        break;
    case 7:
        g_oTheApp.GetRootTask()->GetGameController()->ResetForNewGame();
        if (m_bSiteB)
        {
            AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
            int mission = missionController->FindMissionForFilename(Toshi::TCString("siteb.mis"));
            missionController->SetCurrentMission(mission);
            Toshi::TVector3 centre(500.0f, 0.0f, 500.0f);
            g_oTheApp.GetRootTask()->GetCameraManager()->GetCameraManager()->GetActiveCamera()->StopAllInterpolations();
            g_oTheApp.GetRootTask()->GetCameraManager()->GetCameraManager()->GetActiveCamera()->SetFocalPoint(centre, false);
        }
        SetDefaultGenerationValuesFromCurrent();
        AParkManager::s_eIslandCreationType = static_cast<AParkManager::ISLAND_CREATION>(0);
        AGameController::SetInitialisePark(true);
        delete m_pTerrainPreview;
        m_pTerrainPreview = 0;
        TransferControl(new ADefaultState);
        return true;
    }
    return ARootState::ProcessCommand(command, widget);
}
