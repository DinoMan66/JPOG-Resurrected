// AFrontEndMovieState: the front end movie.
#include "AFrontEndMovieState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndMovieState)

void AFrontEndMovieState::Render()
{
}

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
