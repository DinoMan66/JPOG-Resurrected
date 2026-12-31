// AAnimBreakpoint (SimJP.exe): a point in an animation that calls back.
#ifndef AANIMBREAKPOINT_H
#define AANIMBREAKPOINT_H
#include "TNodeList.h"
#include "AParams.h"

class AAnimBreakpoint;
class AVisibleUnit;

// The function of the unit that a breakpoint calls
struct __declspec(dllexport) AAnimFnPtrWrapper
{
    /* 0x0 */ void (AVisibleUnit::*m_pFunction)(const AAnimBreakpoint* breakpoint);
};

class __declspec(dllexport) AAnimBreakpoint : public Toshi::TNodeList<AAnimBreakpoint>::TNode
{
    friend class AAnimationState;

public:
    AAnimBreakpoint();
    AAnimBreakpoint(const AAnimBreakpoint& other)
    {
        m_ucType = other.m_ucType;
        m_fTime = other.m_fTime;
        m_oCallback = other.m_oCallback;
        m_oUserData.SetNumParams(other.m_oUserData.NumParams());
        for (int i = 0; i < other.m_oUserData.NumParams(); i++)
        {
            m_oUserData.SetParam(i, other.m_oUserData.GetParam(i));
        }
    }
    ~AAnimBreakpoint();
    void SetBPData(unsigned char type, float time, const AParams& userData, const AAnimFnPtrWrapper& callback);
    void ExecuteCallback(AVisibleUnit& unit);
    const AParams& GetUserData() const;
    float GetBPTime() const;
    unsigned char GetType() const;
    static unsigned char __stdcall GetTypeForName(const Toshi::TCString& name);

private:
    /* 0x0C */ unsigned char m_ucType;
    /* 0x10 */ float m_fTime;
    /* 0x14 */ AParams m_oUserData;
    /* 0x20 */ AAnimFnPtrWrapper m_oCallback;
    /* 0x28 */ int m_unk28;

    static char* s_szTypeNames[];             // 3 names
};

#ifdef AANIMBREAKPOINT_SETBPDATA_INLINED    // the units that add breakpoints have it inlined
inline void AAnimBreakpoint::SetBPData(unsigned char type, float time, const AParams& userData, const AAnimFnPtrWrapper& callback)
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
#endif

#endif
