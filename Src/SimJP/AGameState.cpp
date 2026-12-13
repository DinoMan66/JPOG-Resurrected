// AGameState: a state of the running game.
#include "AGameState.h"
#include "AStateClasses.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AGameState)

AGameController* AGameState::GetGameController()
{
    return ms_pGameController;
}

AGameController* AGameState::ms_pGameController;

void AGameState::OnActivate()
{
    ARootState::OnActivate();
}

bool AGameState::ParentAllowed(ARootState& parent)
{
    return !parent.IsA(AFrontEndState::m_sClass);
}

AGameState::AGameState()
{
}

AGameState::~AGameState()
{
}
