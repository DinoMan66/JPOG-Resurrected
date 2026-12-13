// ABINKMoviePlayer (SimJP.exe): status queries and the Bink memory free callback.
#include "TMemory.h"
#include "ABINKMoviePlayer.h"

namespace Toshi
{

bool ABINKMoviePlayer::IsMoviePlaying()
{
    return !m_unk210;
}

bool ABINKMoviePlayer::LoadMovie(char* filename)
{
    return false;
}

void __stdcall ABINKMoviePlayer::RADMEMFREE(void* memory)
{
    tfree(memory);
}

}
