// ACameraMove::SequenceTransition: transitions that are played one after the other.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

SequenceTransition::SequenceTransition()
    : m_apTransitions(10)
{
}

SequenceTransition::~SequenceTransition()
{
    Toshi::TArray<Transition*>::Iterator it = m_apTransitions.Begin();
    while (it != m_apTransitions.End())
    {
        Transition* transition = *it;
        ++it;
        delete transition;
    }
}

void SequenceTransition::Add(Transition* transition)
{
    m_apTransitions.Push(transition);
}

} // namespace ACameraMove
