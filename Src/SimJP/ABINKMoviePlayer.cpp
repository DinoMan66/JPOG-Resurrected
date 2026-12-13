// ABINKMoviePlayer (SimJP.exe)
#include "ABINKMoviePlayer.h"

bool Toshi::ABINKMoviePlayer::CanRenderTiles()
{
    return false;
}

bool Toshi::ABINKMoviePlayer::CloseMovie()
{
    return false;
}

int Toshi::ABINKMoviePlayer::GetFrameBufferHeight()
{
    return m_iFrameBufferHeight;
}

int Toshi::ABINKMoviePlayer::GetFrameBufferWidth()
{
    return m_iFrameBufferWidth;
}

unsigned char* Toshi::ABINKMoviePlayer::GetFrameBufferBits()
{
    return m_pFrameBufferBits;
}

Toshi::TTextureResource* Toshi::ABINKMoviePlayer::GetCurrentTexture()
{
    return m_apTextures[m_iCurrentTexture];
}

Toshi::TTextureResource* Toshi::ABINKMoviePlayer::GetTexture()
{
    return m_apTextures[m_iCurrentTexture];
}

extern "C" __declspec(dllimport) int __stdcall BinkDoFrame(struct BINK* bink);

namespace Toshi
{

bool ABINKMoviePlayer::GetBuffer()
{
    BinkDoFrame(m_pBink);
    return true;
}

} // namespace Toshi
