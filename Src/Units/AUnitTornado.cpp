// The tornado and visitor dialog class functions.
#include "UnitsClasses.h"

bool AUnitTornado::Imp_UpdateMovement(float deltaTime)
{
    AVisibleUnit::Imp_UpdateMovement(deltaTime);
    return true;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitTornado)
TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AUnitVisitorDialog)
