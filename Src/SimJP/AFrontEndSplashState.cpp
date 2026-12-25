// AFrontEndSplashState: the splash screen.
#include "AFrontEndSplashState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AFrontEndSplashState)

bool AFrontEndSplashState::ProcessLostInput(const Toshi::TInputInterface::InputEvent* event, AInputMap* map)
{
    return true;
}

AFrontEndSplashState::~AFrontEndSplashState()
{
}
