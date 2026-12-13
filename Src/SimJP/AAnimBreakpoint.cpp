// AAnimBreakpoint: a point in an animation that calls back.
#include "AAnimBreakpoint.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAnimBreakpoint)

const AParams& AAnimBreakpoint::GetUserData() const
{
    return m_oUserData;
}

float AAnimBreakpoint::GetBPTime() const
{
    return m_fTime;
}

unsigned char AAnimBreakpoint::GetType() const
{
    return m_ucType;
}
