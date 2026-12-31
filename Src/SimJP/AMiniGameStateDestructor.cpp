// AMiniGameState: the destructor. In a file of its own: it calls the destructors of the HUD elements and of the targets out of line.
#include "AMiniGameState.h"
#include "TNewDelete.h"

AMiniGameState::~AMiniGameState()
{
    // The targets belong to the pool, so the lists must not delete them
    m_oTargets.RemoveAll();
    m_oFreeTargets.RemoveAll();
}
