// ABINKMoviePlayer: the part of the frame texture the video covers.
#include "ABINKMoviePlayer.h"
#include "TVector.h"

bool Toshi::ABINKMoviePlayer::GetTextureUVs(Toshi::TVector2& uvMin, Toshi::TVector2& uvMax)
{
    uvMin.x = 0.0f;
    uvMin.y = 0.0f;
    uvMax.x = static_cast<float>(m_iVideoWidth) / static_cast<float>(m_iFrameBufferWidth);
    uvMax.y = static_cast<float>(m_iVideoHeight) / static_cast<float>(m_iFrameBufferHeight);
    return false;
}
