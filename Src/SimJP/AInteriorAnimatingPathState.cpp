// AInteriorAnimatingPath: the state of a user.
#include "AInteriorAnimatingPath.h"
#include "AInteriorAnimatingPathData.h"
#include "AUnit.h"

void AInteriorAnimatingPath::SetUserState(AInteriorPath::AUserData& user, UserState state)
{
    AInteriorAnimatingPathData* data = static_cast<AInteriorAnimatingPathData*>(m_pData);
    user.m_cSpecialState = state;
    user.m_fSpecialTime = 0.0f;
    data->m_ucFlags &= ~2;
}

AInteriorAnimatingPath::AAnimationItemRef* AInteriorAnimatingPath::FindAnimationItemRef(AUnit& unit)
{
    for (Toshi::TQList<AAnimationItemRef>::Iterator it = m_oAnimationRefs.Begin(); it != Toshi::TQList<AAnimationItemRef>::Iterator(m_oAnimationRefs.End()); ++it)
    {
        if (it->m_oUnit != 0 && &unit == it->m_oUnit->m_pUnit)
        {
            return it;
        }
    }
    return 0;
}
