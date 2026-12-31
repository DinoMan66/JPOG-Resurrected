// AMoviePlayer (SimJP.exe)
#include "AMoviePlayer.h"

Toshi::TTextureResource* Toshi::AMoviePlayer::GetTexture()
{
    return 0;
}

bool Toshi::AMoviePlayer::Render_BackBufferBlit()
{
    return false;
}

bool Toshi::AMoviePlayer::Render()
{
    return false;
}

bool Toshi::AMoviePlayer::RenderToFrameBuffer()
{
    return false;
}

bool Toshi::AMoviePlayer::CloseMovie()
{
    return false;
}

void Toshi::AMoviePlayer::SetDoVideo(bool doVideo)
{
    m_bDoVideo = doVideo;
}

void Toshi::AMoviePlayer::RenderMovie(bool render)
{
    m_bRenderMovie = render;
}

void Toshi::AMoviePlayer::SetFrameReady(bool ready)
{
    m_bFrameReady = ready;
}

void Toshi::AMoviePlayer::SetDoAudio(bool doAudio)
{
    m_bDoAudio = doAudio;
}

bool Toshi::AMoviePlayer::IsInitialized()
{
    return m_bInitialized;
}

bool Toshi::AMoviePlayer::IsPaused()
{
    return m_bPaused;
}

namespace Toshi
{

bool AMoviePlayer::RenderToTexture(TTextureResource* texture)
{
    return false;
}

bool AMoviePlayer::GetTextureUVs(TVector2& uvMin, TVector2& uvMax)
{
    return false;
}

bool AMoviePlayer::Update(float deltaTime)
{
    return false;
}

}

bool Toshi::AMoviePlayer::IsFullScreen()
{
    return m_bFullScreen;
}

void Toshi::AMoviePlayer::SetFullScreen(bool fullScreen)
{
    m_bFullScreen = fullScreen;
}

bool Toshi::AMoviePlayer::FrameReady()
{
    return m_bFrameReady;
}

namespace Toshi
{

bool AMoviePlayer::StartMovie(char* filename, bool a, char* subtitles, bool b)
{
    return false;
}

} // namespace Toshi

Toshi::AMoviePlayer::~AMoviePlayer()
{
}

Toshi::AMoviePlayer::AMoviePlayer()
{
    m_unk04 = true;
    m_bInitialized = false;
    m_bFrameReady = false;
    m_bFullScreen = true;
    m_bPaused = false;
    m_bRenderMovie = true;
}
