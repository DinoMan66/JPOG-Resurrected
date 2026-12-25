// AAnimationState: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AAnimationState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAnimationState)

AAnimationState::AAnimationState()
    : m_uiFlags(0),
      m_unk18(0)
{
}

extern const unsigned int g_d45140[];      // the flags of the animation states
extern const unsigned int g_d4520c;        // the flag that asks for the idle lock
extern const int g_d44ea0[];
extern const int g_d44f80[];
extern const int g_d45060[];

bool AAnimationState::NeedIdleLock() const
{
    if (g_d45140[m_uiStateID] & g_d4520c)
    {
        return true;
    }
    return false;
}

bool AAnimationState::Create(unsigned int stateID)
{
    m_uiStateID = stateID;
    m_unk20 = g_d44ea0[stateID];
    m_unk22 = g_d44f80[stateID];
    m_unk24 = g_d45060[stateID];
    return true;
}
