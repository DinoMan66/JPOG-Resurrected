// ACheatActivator: watches the input for cheat codes.
#include "ACheatActivator.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ACheatActivator)

void ACheatActivator::ResetCheatCodeInput()
{
    m_oCommands.m_iCodeLength = 0;
    m_oCommands.m_iCodeStep = 0;
}

bool ACheatActivator::IsCheatActive(ACheatActivator::Cheats cheat)
{
    return m_abCheatActive[cheat];
}

void ACheatActivator::ResetActiveCheats()
{
    for (int i = 0; i < 33; i++)
    {
        m_abCheatActive[i] = false;
    }
}

bool __stdcall ACheatActivator::OnCheatPopupResponse(ACheatActivator* activator, AMessagePopupState* popup,
                                                      AMessagePopupState::ResponseEvent* event)
{
    activator->ActivateCheat(activator->m_ePendingCheat);
    return true;
}
