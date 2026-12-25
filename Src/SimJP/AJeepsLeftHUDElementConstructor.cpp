// AJeepsLeftHUDElement: construction.
#include "AJeepsLeftHUDElement.h"
#include "TNewDelete.h"

AJeepsLeftHUDElement::AJeepsLeftHUDElement()
    : m_iJeepsRemaining(3)
    , m_iMaxJeeps(3)
    , m_bDirty(true)
{
}
