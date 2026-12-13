// AAnimatableObjectType: a kind of animatable object and its animation states.
#include "AAnimatableObjectType.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAnimatableObjectType)

const AAnimationState* AAnimatableObjectType::GetState(OBJECT_ANIM_STATES state) const
{
    return m_apStates[state];
}

AAnimationState* AAnimatableObjectType::GetState(OBJECT_ANIM_STATES state)
{
    if (state >= 50)
        return NULL;
    return const_cast<AAnimationState*>(m_apStates[state]);
}
