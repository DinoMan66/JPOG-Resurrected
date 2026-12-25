// ARootState: construction.
#include "ARootState.h"
#include "TNewDelete.h"

ARootState::ARootState()
    : m_pParent(0)
    , m_pChild(0)
    , m_bAllowExit(true)
    , m_bUnk0D(false)
    , m_bTemporary(false)
{
}
