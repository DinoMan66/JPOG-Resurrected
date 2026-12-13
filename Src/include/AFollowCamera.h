// AFollowCamera (SimJP.exe): the camera that follows a unit.
#ifndef AFOLLOWCAMERA_H
#define AFOLLOWCAMERA_H
#include "AWorldCamera.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFollowCamera : public AWorldCamera
{
    TOSHI_DECLARE_CLASS(AFollowCamera)

public:
    virtual float ConstMaxPitch() const;

public:
    float GetVertMaxLockAngle();
    float GetVertMinLockAngle();
    virtual void SetForwardsOffsetHack(float offset);
    virtual void InputPushDown(float amount);
    virtual float ConstDefaultPitch() const;
    virtual void UnlockVertAngle();

private:
    /* 0x3CC */ unsigned char m_unk3CC[4];
    /* 0x3D0 */ float m_fDefaultPitch;
    /* 0x3D4 */ float m_fForwardsOffset;
    /* 0x3D8 */ unsigned char m_unk3D8[0x8];
    /* 0x3E0 */ float m_fVertLockAngle;
    /* 0x3E4 */ unsigned char m_unk3E4[0x6];
    /* 0x3EA */ bool m_bVertAngleLocked;
    /* 0x3EB */ bool m_bRotationLockAsOffset;
    /* 0x3EC */ float m_fRotationOffset;

public:
    virtual void RotationLockAsOffset(bool lock);

public:
    AFollowCamera();
    virtual ~AFollowCamera();

public:
    virtual void InputPushUp(float amount);
};

#endif
