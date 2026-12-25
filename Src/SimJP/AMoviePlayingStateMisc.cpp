// AMoviePlayingState: the movie starts later.
#include "AMoviePlayingState.h"

void AMoviePlayingState::OnInsertion()
{
    ARootState::OnInsertion();
    m_unk24A = false;
}
