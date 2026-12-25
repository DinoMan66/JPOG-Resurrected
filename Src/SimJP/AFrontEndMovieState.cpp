// AFrontEndMovieState: the front end movie.
#include "AFrontEndMovieState.h"
#include "TNewDelete.h"
#include "ASoundManager.h"
#include "AMusicManager.h"

void AFrontEndMovieState::OnRemoval()
{
    AFrontEndDialogState::OnRemoval();
}

AFrontEndMovieState::AFrontEndMovieState()
    : AFrontEndDialogState("FrontEndMovie")
{
}

AFrontEndMovieState::~AFrontEndMovieState()
{
}

void AFrontEndMovieState::OnActivate()
{
    m_fUnk50 = 10.0f;
    AFrontEndDialogState::OnActivate();
}

void AFrontEndMovieState::OnDeactivate()
{
    ASoundManager::GetInstance()->StopAllSounds();
    AMusicManager::GetInstance()->StopAllMusic();
    AFrontEndDialogState::OnDeactivate();
}
