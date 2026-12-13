// APathLayingState: the state of laying a path.
#include "APathLayingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(APathLayingState)

void APathLayingState::ResetAddPos()
{
    m_iAddPos = m_iStartPos;
}

void APathLayingState::Render()
{
    ARootState::Render();
}

bool APathLayingState::ProcessInput(Toshi::TInputInterface::InputEvent const* event, AInputMap* map)
{
    return AScrollingState::ProcessInput(event, map);
}
