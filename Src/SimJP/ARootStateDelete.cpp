// ARootState: deletes the state and all states below it, the last one first.
#include "ARootState.h"
#include "TNewDelete.h"

void ARootState::ExplicitDelete()
{
    ARootState* parent = m_pParent;
    ARootState* state = this;
    while (state->m_pChild)
    {
        state = state->m_pChild;
    }
    state->OnDeactivate();
    while (state != parent)
    {
        ARootState* removed = state;
        state = state->m_pParent;
        removed->OnRemoval();
        removed->m_pParent = 0;
        removed->m_pChild = 0;
        delete removed;
    }
}
