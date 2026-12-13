// AJeepsLeftHUDElement: the count of remaining jeeps on the HUD.
#include "AJeepsLeftHUDElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AJeepsLeftHUDElement)

void AJeepsLeftHUDElement::SetMaxJeeps(int count)
{
    m_iMaxJeeps = count;
    m_bDirty = true;
}

void AJeepsLeftHUDElement::SetJeepsRemaining(int count)
{
    m_iJeepsRemaining = count;
    m_bDirty = true;
}
