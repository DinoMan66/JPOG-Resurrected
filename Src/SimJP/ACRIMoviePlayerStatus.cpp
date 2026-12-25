// ACRIMoviePlayer (SimJP.exe): playback status and the CRI error callback.
#include "ACRIMoviePlayer.h"

namespace Toshi
{

void __cdecl ACRIMoviePlayer::CRI_err_func(void* object, char* message)
{
}

bool ACRIMoviePlayer::IsMoviePlaying()
{
    if (m_unk04 == true)
    {
        return false;
    }
    return true;
}

}
