// AUnitBehaviour (SimJP.exe): the behaviour a unit is running.
#ifndef AUNITBEHAVIOUR_H
#define AUNITBEHAVIOUR_H
#include "TObject.h"
#include "AParams.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnitBehaviour : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitBehaviour)

public:
    unsigned int GetPrevBehaviour() const;
    AParams& GetPassedParams();
    bool IsCallStackEmpty();
    void ClearLookFSM();

private:
    /* 0x04 */ unsigned char m_unk04[0x8];
    /* 0x0C */ unsigned int m_uiPrevBehaviour;
    /* 0x10 */ unsigned char m_unk10[0x1C];
    /* 0x2C */ AParams m_oPassedParams;
    /* 0x30 */ unsigned char m_unk30[0x154];
    /* 0x184 */ int m_iCallStackDepth;
    /* 0x188 */ unsigned char m_unk188[0x10];
    /* 0x198 */ int m_iLookFSM;
};

#endif
