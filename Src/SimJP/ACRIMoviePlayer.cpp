// ACRIMoviePlayer (SimJP.exe)
#include "ACRIMoviePlayer.h"

unsigned char* Toshi::ACRIMoviePlayer::GetFrameBufferBits()
{
    return 0;
}

bool Toshi::ACRIMoviePlayer::FreeDolby()
{
    return false;
}

bool Toshi::ACRIMoviePlayer::InitializeDolby()
{
    return false;
}

Toshi::TTextureResource* Toshi::ACRIMoviePlayer::GetTexture()
{
    return m_pTexture;
}

int Toshi::ACRIMoviePlayer::GetFrameBufferHeight()
{
    return m_iFrameBufferHeight;
}

int Toshi::ACRIMoviePlayer::GetFrameBufferWidth()
{
    return m_iFrameBufferWidth;
}
