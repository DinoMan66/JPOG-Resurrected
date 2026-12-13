// AActionPoint (SimJP.exe): a place where a unit can act.
#ifndef AACTIONPOINT_H
#define AACTIONPOINT_H
#include "TObject.h"
#include "AAnimatableObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AActionPoint : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AActionPoint)

public:
    float GetMaxApproachAngle() const;
    const Toshi::TVector3& GetRelativePos() const;

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ unsigned int m_uiValidActions;
    /* 0x14 */ float m_fMaxApproachAngle;
    /* 0x18 */ Toshi::TVector3 m_oRelativePos;

public:
    void SetAction(OBJECT_ANIM_STATES state, bool valid);
    bool IsActionValid(OBJECT_ANIM_STATES state) const;

public:
    void GetApproachDirection(Toshi::TVector3& direction) const;

private:
    /* 0x24 */ Toshi::TQuaternion m_oRotation;
};

#endif
