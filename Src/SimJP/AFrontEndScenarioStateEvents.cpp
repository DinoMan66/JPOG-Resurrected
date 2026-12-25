// AFrontEndScenarioState: the commands and events that start a mission.
#include "AFrontEndScenarioState.h"
#include "AApplication.h"
#include "AMissionController.h"
#include "AMoviePlayer.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "PGUIItemData.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"

extern AApplication g_oTheApp;

// The movie of the front end stops before the scenarios are shown.
void AFrontEndScenarioState::OnActivate()
{
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer != 0)
    {
        moviePlayer->RenderMovie(false);
        moviePlayer->StopMovie();
    }
    AFrontEndDialogState::OnActivate();
}

bool AFrontEndScenarioState::ProcessCommand(AGUICommands::eSimJPCommandEnum command, Toshi::TGUIWidget* widget)
{
    switch (command)
    {
    case 7:
    {
        AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
        int mission = missionController->FindMissionForName(m_pMissionList->GetSelectedItem()->GetParameterValues()[0].GetTLString());
        if (missionController->IsMissionEnabled(mission) && missionController->IsMissionOpen(mission))
        {
            Start();
        }
        else
        {
            ASoundManager::GetInstance()->PlaySound(11);
        }
        return true;
    }
    }
    return ARootState::ProcessCommand(command, widget);
}

bool AFrontEndScenarioState::OnStartEvent(AFrontEndScenarioState* state, PGUIButton* button, Toshi::TGUIActionEvent* event)
{
    AMissionController* missionController = g_oTheApp.GetRootTask()->GetMissionController();
    int mission = missionController->FindMissionForName(state->m_pMissionList->GetSelectedItem()->GetParameterValues()[0].GetTLString());
    if (missionController->IsMissionEnabled(mission) && missionController->IsMissionOpen(mission))
    {
        state->Start();
    }
    else
    {
        ASoundManager::GetInstance()->PlaySound(11);
    }
    return true;
}
