// AMoviePlayingState: the movie and the pause of the park behind it.
#include "AMoviePlayingState.h"
#include "AMoviePlayer.h"
#include "ADialogClasses.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "AParkManager.h"
#include "PGUIDialog.h"
#include "TGUIScreen.h"
#include "TSystem.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

extern "C" char* __cdecl strcpy(char* destination, const char* source);

AMoviePlayingState::AMoviePlayingState(AGameController::MOVIE movie, const char* fileName, char* subtitles, bool loop, ARootState* nextState, bool unk24C)
    : m_eMovie(movie), m_bControllerLost(false), m_bGamePaused(false)
{
    if (fileName)
    {
        strcpy(m_szFileName, fileName);
    }
    else
    {
        Toshi::TSystem::MemSet(m_szFileName, 0, sizeof(m_szFileName));
    }
    if (subtitles)
    {
        strcpy(m_szSubtitles, subtitles);
    }
    else
    {
        Toshi::TSystem::MemSet(m_szSubtitles, 0, sizeof(m_szSubtitles));
    }
    m_bLoop = loop;
    m_unk250 = 5.0f;
    m_bStarted = false;
    m_pNextState = nextState;
    m_bInGame = false;
    g_oTheApp.GetRootTask()->GetGUISystem();
    m_unk24C = unk24C;
}

bool AMoviePlayingState::ProcessInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    if (event->GetEventType() == 0)
    {
        if ((event->GetDoodad() > 0x20000 && event->GetDoodad() < 0x20080) || (event->GetDoodad() > 0x30000 && event->GetDoodad() < 0x3000D))
        {
            m_unk24A = true;
        }
    }
    return true;
}

void AMoviePlayingState::OnRemoval()
{
    g_oTheApp.GetRootTask()->GetGUISystem();
    AGUISystem::GetGUISystem()->GetCachedGameDialog(&AWindowsOptionsDialog::m_sClass)->GetGUIDialog()->SetVisible(true);
    ARootState::OnRemoval();
}

void AMoviePlayingState::OnActivate()
{
    ARootState::OnActivate();
    m_unk250 = 1.0f;
    m_bStarted = false;
    m_unk24A = false;
    g_oTheApp.GetRootTask()->GetGUISystem()->GetScreen()->SetPointerVisible(false);
}

void AMoviePlayingState::OnDeactivate()
{
    AGUISystem* guiSystem = g_oTheApp.GetRootTask()->GetGUISystem();
    Toshi::AMoviePlayer* moviePlayer = g_oTheApp.GetRootTask()->GetMoviePlayer();
    if (moviePlayer)
    {
        moviePlayer->StopMovie();
    }
    m_bStarted = false;
    if (!m_bInGame)
    {
        SetGamePaused(false);
    }
    guiSystem->GetScreen()->SetPointerVisible(true);
    ARootState::OnDeactivate();
}

void AMoviePlayingState::SetGamePaused(bool pause)
{
    AParkManager* parkManager = AParkManager::GetParkManager();
    if (parkManager && pause != m_bGamePaused)
    {
        m_bGamePaused = pause;
        parkManager->Pause(pause);
    }
}
