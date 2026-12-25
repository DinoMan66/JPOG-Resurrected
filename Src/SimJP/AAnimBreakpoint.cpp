// AAnimBreakpoint: a point in an animation that calls back.
#include "AAnimBreakpoint.h"
#include "TCString.h"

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

unsigned char __stdcall AAnimBreakpoint::GetTypeForName(const Toshi::TCString& name)
{
    unsigned int type;
    for (type = 0; type < 3; type++)
    {
        if (name.CompareNoCase(s_szTypeNames[type], -1) == 0)
        {
            break;
        }
    }
    return static_cast<unsigned char>(type);
}
