// AScopeCamera (SimJP.exe): the aiming camera used from a jeep or helicopter.
#ifndef ASCOPECAMERA_H
#define ASCOPECAMERA_H
#include "AWorldCamera.h"

class AScopeCamera : public AWorldCamera
{
    TOSHI_DECLARE_CLASS(AScopeCamera)

private:
    void f51dfb0(float x, float y, bool free);
    void f50b260(const Toshi::TVector3& position, bool immediate);

public:
    void SetVertBoundAngleDown(float angle);
    void SetVertBoundAngleUp(float angle);
    void SetHorizBoundAngle(float angle);
    virtual float ConstDefaultDistance() const;
    virtual bool ConstClipToWorld() const;
    virtual float ConstMinDistance() const;
    virtual float ConstMaxDistance() const;
    virtual float ConstMaxAltitude() const;
    virtual float ConstMinAltitude() const;
    virtual int GetTargetSelectionType() const;
    virtual const Toshi::TVector2& GetAimCursorInScreenCoords() const;
    void MoveViewFree(float x, float y);
    bool IsAimCursorLocked() const;
    virtual void InputPushLeft(float amount);
    virtual void InputPushRight(float amount);
    virtual void InputPushBackwards(float amount);
    virtual void InputPushForwards(float amount);
    void SnapFacingToBaseFacing();
    void SetBaseFacing(const Toshi::TVector3& facing);
    void SetBasePosition(const Toshi::TVector3& position);
private:
    void UpdatePosition();

    /* 0x3CC */ unsigned char m_unk3CC[0x10];
    /* 0x3DC */ Toshi::TVector2 m_oAimCursor;
    /* 0x3E4 */ float m_fAimYaw;
    /* 0x3E8 */ float m_fAimPitch;
    /* 0x3EC */ unsigned char m_unk3EC[8];
    /* 0x3F4 */ Toshi::TVector3 m_oBasePosition;
    /* 0x400 */ Toshi::TVector3 m_oBaseFacing;
    /* 0x40C */ float m_fHorizBoundAngle;
    /* 0x410 */ float m_fVertBoundAngleUp;
    /* 0x414 */ float m_fVertBoundAngleDown;

private:
    void ClampCameraFacingToBounds();
    void ClampCameraFacingToBounds(bool& clampedX, bool& clampedY);
};

#endif
