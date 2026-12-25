// AScopeCamera (SimJP.exe): the aiming camera used from a jeep or helicopter.
#ifndef ASCOPECAMERA_H
#define ASCOPECAMERA_H
#include "AWorldCamera.h"
#include "TManagedPtr.h"
#include "AActiveUnit.h"

class AScopeCamera : public AWorldCamera
{
    friend class ATurretControlState;
    TOSHI_DECLARE_CLASS(AScopeCamera)

public:
    AScopeCamera();
    virtual ~AScopeCamera();

private:

public:
    __declspec(dllexport) void SetVertBoundAngleDown(float angle)
    {
        m_fVertBoundAngleDown = angle;
    }
    __declspec(dllexport) void SetVertBoundAngleUp(float angle)
    {
        m_fVertBoundAngleUp = angle;
    }
    __declspec(dllexport) void SetHorizBoundAngle(float angle)
    {
        m_fHorizBoundAngle = angle;
    }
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
    void SnapFacingToAimCursor();
    void SetZoomEffect(float zoom);
    void LockAimCursor(bool lock);
    virtual const ACamera& operator=(const ACamera& other);
private:
    void SetAimToCentre();
public:
    void SetBaseFacing(const Toshi::TVector3& facing);
    void SetBasePosition(const Toshi::TVector3& position);
private:
    void UpdatePosition();

    /* 0x3CC */ float m_unk3CC;
    /* 0x3D0 */ float m_unk3D0;
    /* 0x3D4 */ float m_unk3D4;
    /* 0x3D8 */ float m_unk3D8;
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

private:
    /* 0x418 */ Toshi::TManagedPtr<AUnitProxy> m_unk418;
    /* 0x41C */ int m_unk41C;
    /* 0x420 */ float m_unk420;
    /* 0x424 */ float m_unk424;
    /* 0x428 */ float m_unk428;
    /* 0x42C */ float m_unk42C;
    /* 0x430 */ float m_unk430;
    /* 0x434 */ int m_unk434;
    /* 0x438 */ int m_unk438;
    /* 0x43C */ int m_unk43C;
    /* 0x440 */ int m_unk440;
    /* 0x444 */ unsigned char m_unk444[0x4]; // not recovered yet
public:
    virtual bool OnUpdate(float);

public:
    virtual float ConstMinPitch() const;

public:
    virtual float ConstMaxPitch() const;

public:
    virtual void GetTargetRay(Toshi::TVector3 &, Toshi::TVector3 &) const;

private:
    virtual void SetCameraFlags();

    // virtual functions in the original vtable order
public:
    virtual void SetFacing(Toshi::TVector3 const &);
    virtual void GetBaseTargetRay(Toshi::TVector3 &, Toshi::TVector3 &) const;

public:
    void MoveAim(float, float, bool);

public:
    void AttachToUnit(AUnit *, Toshi::TCString const &, bool, bool);
    void AttachToUnit(AUnit *, int, bool, bool);

private:
    void UpdateAttachPosition();
    void UpdateFacing();

public:
    void StopAttachToUnit();

public:
    void SetAimToPos(Toshi::TVector3 const &);
    void Recoil(float, float);
};

#endif
