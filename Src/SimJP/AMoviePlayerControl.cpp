// AMoviePlayer (SimJP.exe): playback control of the movie player base class.
#include "AMoviePlayer.h"

namespace Toshi
{

void AMoviePlayer::SetLocaleInfoA(char* locale)
{
}

bool AMoviePlayer::IsMoviePlaying()
{
    return !m_unk04;
}

bool AMoviePlayer::PauseMovie(bool pause)
{
    m_bPaused = pause;
    return false;
}

bool AMoviePlayer::StopMovie()
{
    m_unk04 = true;
    return false;
}

bool AMoviePlayer::ShutdownMoviePlayer()
{
    if (m_bInitialized == true)
    {
        m_bInitialized = false;
    }
    return false;
}

bool AMoviePlayer::InitializeMoviePlayer()
{
    if (!m_bInitialized)
    {
        m_bInitialized = true;
    }
    return false;
}

}
