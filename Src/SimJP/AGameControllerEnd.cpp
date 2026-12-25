// AGameController: the end of the game and movies.
#include "AGameController.h"
#include "AApplication.h"
#include "AMoviePlayingState.h"
#include "AParkManager.h"
#include "ARootStateController.h"
#include "ARootTask.h"
#include "ATarget.h"
#include "ATargetController.h"
#include "AUnitManager.h"
#include "TNewDelete.h"
#include "AMoviePlayer.h"

extern AApplication g_oTheApp;

void AGameController::OnDeactivate()
{
    if (m_pTargetController)
    {
        m_pTargetController->Activate(false);
    }
    m_pUnitManager->Activate(false);
    m_pParkManager->Activate(false);
    m_pTarget->Activate(false);
    Toshi::TTask::OnDeactivate();
}

bool __stdcall AGameController::PlayMovieAux(AGameController::MOVIE movie, const char* fileName, ARootState* nextState, bool inGame)
{
    AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer)
    {
        moviePlayer->StopMovie();
    }
    AMoviePlayingState* state = new AMoviePlayingState(movie, fileName, 0, false, nextState, false);
    ARootStateController* controller = g_oTheApp.GetRootTask()->GetRootStateController();
    state->SetInGame(inGame);
    controller->TransferControl(state);
    return true;
}
