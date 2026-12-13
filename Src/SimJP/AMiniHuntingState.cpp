// AMiniHuntingState: the hunting mini game.
#include "AMiniHuntingState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AMiniHuntingState)

void AMiniHuntingState::UpdateContextButtons()
{
}

bool AMiniHuntingState::ShotTarget(AUnit* unit, const Toshi::TVector3& position, AMiniGameState::UnitShotPosition shotPosition)
{
    return false;
}

void AMiniHuntingState::ShowActualWeapons(bool show)
{
}

void AMiniHuntingState::OnDeactivate()
{
    AMiniGameState::OnDeactivate();
}

void AMiniHuntingState::OnActivate()
{
    AMiniGameState::OnActivate();
}

void AMiniHuntingState::OnInsertion()
{
    AMiniGameState::OnInsertion();
}

AMiniHuntingState::AMiniHuntingState(AUnit* unit)
    : AMiniGameState(unit)
{
}

AMiniHuntingState::~AMiniHuntingState()
{
}
