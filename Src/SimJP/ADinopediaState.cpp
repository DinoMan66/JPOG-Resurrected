// ADinopediaState: the state that shows the dinopedia.
#include "ADinopediaState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ADinopediaState)

bool ADinopediaState::ParentAllowed(ARootState& parent)
{
    return true;
}

bool ADinopediaState::OnUpdate(float deltaTime)
{
    return true;
}

ADinopediaState::~ADinopediaState()
{
}
