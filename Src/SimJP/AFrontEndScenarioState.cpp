// AFrontEndScenarioState: the front end screen that picks a scenario.
#include "AFrontEndScenarioState.h"
#include "TNewDelete.h"
#include "AMissionController.h"
#include "TFile.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFrontEndScenarioState)

void AFrontEndScenarioState::Render()
{
}

void AFrontEndScenarioState::OnDeactivate()
{
    AFrontEndDialogState::OnDeactivate();
}

void AFrontEndScenarioState::OnRemoval()
{
    AFrontEndDialogState::OnRemoval();
}

bool AFrontEndScenarioState::OnUpdate(float deltaTime)
{
    return AFrontEndDialogState::OnUpdate(deltaTime);
}

void AFrontEndScenarioState::UpdatePreview(int mission)
{
    Toshi::TCString fileName = AMissionController::GetInstance()->GetMissionPreviewName(mission);
    Toshi::TCString path("local:");
    path.Concat(fileName, -1);
    Toshi::TFile* file = Toshi::TFile::Create(path, 1);
    if (file)
    {
        Toshi::TFile::Destroy(file);
        m_oHUDState.ClearBackgroundPicture();
        m_oHUDState.SetBackgroundMatLib(fileName);
    }
    else
    {
        m_oHUDState.ClearBackgroundPicture();
        m_oHUDState.SetBackgroundMatLib("Data/Matlibs/bkg_ParkEmgy.tml");
    }
}
