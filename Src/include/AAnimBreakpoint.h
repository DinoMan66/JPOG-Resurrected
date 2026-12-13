// AAnimBreakpoint (SimJP.exe): a point in an animation that calls back.
#ifndef AANIMBREAKPOINT_H
#define AANIMBREAKPOINT_H
#include "TObject.h"
#include "AParams.h"

using Toshi::TClass;
using Toshi::TObject;

class AAnimBreakpoint : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimBreakpoint)

public:
    const AParams& GetUserData() const;
    float GetBPTime() const;
    unsigned char GetType() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ unsigned char m_ucType;
    /* 0x0D */ unsigned char m_unk0D[0x3];
    /* 0x10 */ float m_fTime;
    /* 0x14 */ AParams m_oUserData;
};

#endif
