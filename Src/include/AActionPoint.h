// AActionPoint (SimJP.exe): a place where a unit can act.
#ifndef AACTIONPOINT_H
#define AACTIONPOINT_H
#include "TObject.h"
#include "TNodeList.h"
#include "AAnimatableObject.h"
#include "TMath.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

// Not a TObject: its vtable holds only the destructor.
class __declspec(dllexport) AActionPoint : public Toshi::TNodeList<AActionPoint>::TNode
{
public:
    AActionPoint(float maxApproachAngle = Toshi::TMath::PI, const Toshi::TVector3& relativePos = Toshi::TVector3::VEC_ZERO,
                 const Toshi::TQuaternion& rotation = Toshi::TQuaternion::IDENTITY);
    AActionPoint(const AActionPoint& other);
    virtual ~AActionPoint();
    AActionPoint& operator=(const AActionPoint& other);
    float GetMaxApproachAngle() const;
    const Toshi::TVector3& GetRelativePos() const;

private:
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
