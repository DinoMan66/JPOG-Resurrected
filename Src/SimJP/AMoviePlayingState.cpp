// AMoviePlayingState: the state that plays a movie.
#include "AMoviePlayingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMoviePlayingState)

void AMoviePlayingState::SetInGame(bool inGame)
{
    m_bInGame = inGame;
}

bool AMoviePlayingState::ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    return true;
}

void AMoviePlayingState::ProcessControllerLoss(Toshi::TInputDevice* device)
{
    m_bControllerLost = true;
}

AMoviePlayingState::~AMoviePlayingState()
{
}
