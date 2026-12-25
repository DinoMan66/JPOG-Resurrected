// AFollowCamera (SimJP.exe): the camera that follows a unit.
#ifndef AFOLLOWCAMERA_H
#define AFOLLOWCAMERA_H
#include "AWorldCamera.h"
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) AFollowCamera : public AWorldCamera
{
    TOSHI_DECLARE_CLASS(AFollowCamera)

public:
    virtual const ACamera& operator=(const ACamera& other);
    virtual float ConstMaxPitch() const;

public:
    float GetVertMaxLockAngle();
    float GetVertMinLockAngle();
    virtual void InputPushDown(float amount);
    virtual float ConstDefaultPitch() const;

private:
protected:
    /* 0x3CC */ unsigned int m_uiUnitUID;           // name: caller (AMiniGameFollowCamera::ClearInterpolateFlag)
    /* 0x3D0 */ float m_fDefaultPitch;
    /* 0x3D4 */ float m_fForwardsOffset;
    /* 0x3D8 */ float m_unk3D8;
    /* 0x3DC */ float m_unk3DC;
    /* 0x3E0 */ float m_fVertLockAngle;
    /* 0x3E4 */ float m_unk3E4;
    /* 0x3E8 */ unsigned char m_unk3E8;
    /* 0x3E9 */ bool m_bHorizAngleLocked;     // name: guess (UnlockHorizAngle clears it)
    /* 0x3EA */ bool m_bVertAngleLocked;
    /* 0x3EB */ bool m_bRotationLockAsOffset;
    /* 0x3EC */ float m_fRotationOffset;


public:
    AFollowCamera();
    virtual ~AFollowCamera();

public:
    virtual void InputPushUp(float amount);

    virtual void InputZoomOut(float amount);
    virtual void InputRotateRight(float amount);
    virtual void InputPushLeft(float amount);
    virtual void InputPushBackwards(float amount);
    // Each turns the input round and passes it to the opposite direction's handler.
    virtual void InputZoomIn(float amount);
    virtual void InputRotateLeft(float amount);
    virtual void InputPushRight(float amount);
    virtual void InputPushForwards(float amount);
public:
    virtual bool OnUpdate(float);

public:
    virtual void SetFollowDistance();

public:
    virtual float ConstMaxDistance() const;

public:
    virtual float ConstMinDistance() const;

public:
    virtual float ConstMinPitch() const;

protected:
    virtual float ConstMinAltitude() const;

protected:
    virtual void ClipFocalPoint(Toshi::TVector3 &);

    // virtual functions in the original vtable order
public:
    virtual void SetForwardsOffsetHack(float offset);
    virtual void RotationLockAsOffset(bool lock);
    virtual void LockHorizAngle(float, float, bool);
    virtual void LockVertAngle(float, float);
    virtual void UnlockHorizAngle();
    virtual void UnlockVertAngle();
    virtual float GetDesiredDist() const;
};

#endif
