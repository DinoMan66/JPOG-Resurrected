// AJeepsLeftHUDElement: the count of remaining jeeps on the HUD.
#include "AJeepsLeftHUDElement.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AJeepsLeftHUDElement)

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

void AJeepsLeftHUDElement::Imp_UpdateAesthetics(float deltaTime)
{
    if (m_bDirty == true)
    {
        m_bDirty = false;
        for (int i = 1; i <= 5; i++)
        {
            if (i > m_iJeepsRemaining)
            {
                m_apJeepIcons[i - 1]->SetState(4u, 0u);
            }
            else
            {
                m_apJeepIcons[i - 1]->SetState(4u, 4u);
            }
        }
        Toshi::TGUIWidget* widget = f5ae7f0();
        if (widget)
        {
            widget->Pack();
            widget->Layout(-1, -1);
        }
    }
}
