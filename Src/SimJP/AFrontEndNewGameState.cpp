// AFrontEndNewGameState: the front end screen for a new game.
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

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFrontEndNewGameState)

bool AFrontEndNewGameState::HasInitialized()
{
    return m_bInitialized;
}

void AFrontEndNewGameState::ShowTrees(bool show)
{
    m_pTerrainPreview->ShowTrees(show);
}

void AFrontEndNewGameState::GenTextureFromTerrain(bool show)
{
    m_pTerrainPreview->GenTextureFromTerrain(show);
}

void AFrontEndNewGameState::GenerateTrees()
{
    if (m_bInitialized == true)
    {
        m_pTerrainPreview->m_bRotateIsland = true;
        m_pTerrainPreview->GenerateTrees();
    }
}

void AFrontEndNewGameState::GenerateTerrain()
{
    if (m_bInitialized == true)
    {
        m_pTerrainPreview->m_bRotateIsland = true;
        m_pTerrainPreview->GenerateTerrain();
    }
}

void AFrontEndNewGameState::Render()
{
    m_pTerrainPreview->Render();
}

void AFrontEndNewGameState::SetSiteB(bool siteB)
{
    m_bSiteB = siteB;
}

bool __stdcall AFrontEndNewGameState::OnStartEvent(AFrontEndNewGameState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    state->ProcessCommand((AGUICommands::eSimJPCommandEnum)7, 0);
    return true;
}

bool __stdcall AFrontEndNewGameState::OnGenerateEvent(AFrontEndNewGameState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    state->ProcessCommand((AGUICommands::eSimJPCommandEnum)0xF, 0);
    return true;
}

bool AFrontEndNewGameState::OnUpdate(float deltaTime)
{
    m_unk140 += deltaTime;
    m_pTerrainPreview->Update(deltaTime);
    return AFrontEndDialogState::OnUpdate(deltaTime);
}

void AFrontEndNewGameState::SetDefaultGenerationValuesFromCurrent()
{
    ASimJPHeightField::sm_uiDefaultSeed = m_uiSeed;
    ASimJPHeightField::sm_fDefaultIslandShapePower = m_fIslandShape;
    ASimJPHeightField::sm_iDefaultNoOfMountains = m_ucMountains;
    ASimJPHeightField::sm_iDefaultNoOfRivers = m_ucRiverCount;
    ASimJPHeightField::sm_iDefaultNoOfRiverJoins = m_ucRiverSize;
    ATreeManager::sm_iDefaultNoOfClumpingPoints = m_unk68;
    ATreeManager::sm_iDefaultClumpingDist = m_unk6C;
    ATreeManager::sm_fDefaultChanceOfTreesOutsideClump = m_unk70;
    ATreeManager::sm_fDefaultChanceOfTreesOnFlatGround = m_unk74;
    ATreeManager::sm_fDefaultChanceOfTreesOnSteepGround = m_unk78;
    ATreeManager::sm_fDefaultNoise = m_unk7C;
    ATreeManager::sm_fDefaultChanceOfAppearingHigh = m_unk80;
}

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
