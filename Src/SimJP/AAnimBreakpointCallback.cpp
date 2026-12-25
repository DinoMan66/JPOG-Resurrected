// AAnimBreakpoint: what happens at the breakpoint.
#include "AAnimBreakpoint.h"
#include "AActiveUnit.h"

void AAnimBreakpoint::SetBPData(unsigned char type, float time, const AParams& userData, const AAnimFnPtrWrapper& callback)
{
    m_ucType = type;
    m_fTime = time;
    m_oUserData.SetNumParams(userData.NumParams());
    for (int i = 0; i < userData.NumParams(); i++)
    {
        m_oUserData.SetParam(i, userData.GetParam(i));
    }
    m_oCallback = callback;
}

void AAnimBreakpoint::ExecuteCallback(AVisibleUnit& unit)
{
    (unit.*m_oCallback.m_pFunction)(this);
}
