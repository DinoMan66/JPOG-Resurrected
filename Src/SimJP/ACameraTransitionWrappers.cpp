// ACameraMove: the transitions that wrap another one.
#include "ACameraMove.h"

using namespace ACameraMove;

TimeScaleTransition::TimeScaleTransition(Transition* transition, float timeScale) : m_pChild(transition)
{
    SetTimeScale(timeScale);
}

ReverseTransition::ReverseTransition(Transition* transition) : m_pChild(transition)
{
    m_fLength = transition->GetLength();
}
