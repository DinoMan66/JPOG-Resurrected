// AAnimatableObjectType: the end of the animation states.
#include "AAnimatableObjectType.h"
#include "AAnimationState.h"
#include "TNewDelete.h"

AAnimatableObjectType::~AAnimatableObjectType()
{
    for (int i = 0; i < NUM_STATES; i++)
    {
        if (m_apStates[i])
        {
            delete m_apStates[i];
            m_apStates[i] = 0;
        }
    }
}
