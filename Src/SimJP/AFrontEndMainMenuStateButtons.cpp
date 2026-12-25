// AFrontEndMainMenuState: what the buttons of the main menu do.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ADialogClasses.h"
#include "ADinopediaState.h"
#include "AFrontEndNewGameState.h"
#include "AFrontEndScenarioState.h"
#include "AGameController.h"
#include "ALoadSaveState.h"
#include "AModelRepos.h"
#include "AMoviePlayer.h"
#include "AMusicManager.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "TLString.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

bool __stdcall AFrontEndMainMenuState::OnNewGameAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    AMusicManager::GetInstance()->StopAllMusic();
    g_oTheApp.GetRootTask()->GetParticleSystem()->CreateModels();
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    AGameController::PlayMovieExplicit(m_szOpenGateMovieName, new AFrontEndNewGameState(false));
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnExercisesAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    AFrontEndScenarioState::SetMissionMode(false);
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    AFrontEndScenarioState::SetMissionMode(false);
    AGameController::PlayMovieExplicit(m_szOpenGateMovieName, new AFrontEndScenarioState());
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnMissionsAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    AFrontEndScenarioState::SetMissionMode(true);
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    AGameController::PlayMovieExplicit(m_szOpenGateMovieName, new AFrontEndScenarioState());
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnLoadGameAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    state->TransferControl(ALoadSaveState::CreateState(5));
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnOptionsAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
    }
    state->TransferControl(new AFrontEndOptionsState(&AWindowsOptionsDialog::m_sClass));
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnSiteBAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    AMusicManager::GetInstance()->StopAllMusic();
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    AGameController::PlayMovieExplicit(m_szOpenGateMovieName, new AFrontEndNewGameState(true));
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnDinopediaAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (movie)
    {
        movie->RenderMovie(false);
        movie->StopMovie();
    }
    state->TransferControl(new ADinopediaState());
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnQuitAction(AFrontEndMainMenuState* state, PGUIPushButton* button, Toshi::TGUIActionEvent* event)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    AMessagePopupState* popup = new AMessagePopupState(locale->Get(0x100A), locale->Get(0x105E), false,
        static_cast<AGUICommands::eSimJPCommandEnum>(0x12),
        static_cast<AGUICommands::eSimJPCommandEnum>(0x13), static_cast<AGUICommands::eSimJPCommandEnum>(0),
        static_cast<AGUICommands::eSimJPCommandEnum>(0), false, 60.0f);
    state->m_oQuitResponseListener.Connect(&popup->m_oResponseEmitter, state, OnQuitResponse, 0);
    state->m_bQuit = true;
    state->TransferControl(popup);
    return true;
}

bool __stdcall AFrontEndMainMenuState::OnQuitResponse(AFrontEndMainMenuState* state, AMessagePopupState* popup, AMessagePopupState::ResponseEvent* event)
{
    if (event->m_eCommand == 0x12)
    {
        Toshi::AMoviePlayer* movie = g_oTheApp.GetRootTask()->GetMoviePlayer();
        if (movie)
        {
            movie->StopMovie();
            movie->ShutdownMoviePlayer();
        }
        g_oTheApp.GetRootTask()->GetParticleSystem()->DestroyModels();
        g_oTheApp.GetRootTask()->GetAnimationSystem()->GetModelRepos()->UnloadAllModels();
        state->RemoveChild();
        g_oTheApp.Destroy();
    }
    else
    {
        popup->RemoveSelf();
        state->m_bQuit = false;
    }
    return false;
}

bool AFrontEndMainMenuState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* inputMap)
{
    if (event->GetDoodad() == 0x10019 || event->GetDoodad() == 0x1001A || event->GetDoodad() == 0x1001B)
    {
        bool moved = false;
        for (int i = 0; i < event->GetAxisCount(); i++)
        {
            if (event->GetMagnitudeFloat(i) > 0.0f)
            {
                moved = true;
                break;
            }
        }
        if (moved == true)
        {
            m_fIdleTime = 0.0f;
        }
    }
    else
    {
        m_fIdleTime = 0.0f;
    }
    return ARootState::ProcessInput(event, inputMap);
}
