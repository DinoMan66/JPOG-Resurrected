// ACamera (SimJP.exe): base class of the game cameras.
#ifndef ACAMERA_H
#define ACAMERA_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnit;

class ACamera : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ACamera)

public:
    enum FLAGS { };

    ACamera();
public:
    // Declared in vtable slot order; the slots of the camera are listed on the right. Overloads take
    // their slots in reverse declaration order.
    virtual void vf3();
    virtual void vf4();
    virtual bool OnCreate();                                                    // 5
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual AUnit* GetFollowUnit();                                             // 15
    virtual void SetFollowDistance();
    virtual void vf17();
    virtual void InputPushForwards(float amount);                               // 18
    virtual void InputPushBackwards(float amount);
    virtual void InputPushRight(float amount);
    virtual void InputPushLeft(float amount);
    virtual void InputPushUp(float amount);
    virtual void InputPushDown(float amount);
    virtual void InputRotateLeft(float amount);                                 // 25
    virtual void InputRotateLeft();
    virtual void InputRotateRight(float amount);
    virtual void InputRotateRight();
    virtual void InputRotateUp(float amount);
    virtual void InputRotateUp();
    virtual void InputRotateDown(float amount);
    virtual void InputRotateDown();
    virtual void InputZoomIn(float amount);
    virtual void InputZoomIn();
    virtual void InputZoomOut(float amount);                                    // 35
    virtual void InputZoomOut();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual float ConstMaxDistance() const;                                     // 39
    virtual float ConstMinDistance() const;
    virtual bool ConstClipToWorld() const;
    virtual float ConstMinPitch() const;
    virtual float ConstMaxPitch() const;
    virtual float ConstDefaultDistance() const;
    virtual float ConstDefaultPitch() const;
    virtual float ConstRotationAccelerationAngle() const;
    virtual float ConstRotationMaxVelocity() const;
    virtual float ConstTerrainOffset() const;
protected:
    virtual float ConstMinAltitude() const;                                     // 49
    virtual float ConstMaxAltitude() const;
public:
    virtual void vf51();
    virtual void vf52();
    virtual const Toshi::TQuaternion& GetOrientation() const;                   // 53
    virtual int GetTargetSelectionType() const;                                 // 54
    virtual void GetTargetPosition(Toshi::TVector3& position) const;
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
protected:
    virtual void ClipFocalPoint(Toshi::TVector3& point);                        // 60
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
public:
    virtual void SetFacing(const Toshi::TVector3& facing);                      // 64
protected:
    void SetRotationDirect(float rotation);
    void SetPitchDirect(float pitch);
    void SetFPAboveTerrain(bool enable);
    void SetLockDefaultPitch(bool enable);
    void SetFlag(FLAGS flag, bool enable);
    const Toshi::TQuaternion& GetDesiredOrientation() const;
    void IncreaseDistance(float amount);
    void RotateVPUp(float amount);
    void RotateVPRight(float amount);
    bool GetFlag(FLAGS flag) const;
public:
    float GetFieldOfView() const;
    void SetIgnoreTerrain(bool ignore);
    void SetWideScreenMode(bool enable);
    void SetAutoFieldOfView(bool enable);
    void SetFieldOfView(float fieldOfView);
    void GetFacing(Toshi::TQuaternion& facing);
    float GetDistance() const;
    float GetProjectionCentreY() const;
    float GetProjectionCentreX() const;
    const Toshi::TVector3& GetFocalPoint() const;

protected:
    void f50b510(float distance, bool immediate);
    void f50b640(float pitch, bool immediate);
    void f50c560(float amount);
    void f50c580(float amount);
    void f50c5b0(float amount);
    void f50bf00(float amount);
    void f50b720(const Toshi::TVector3& facing);

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ float m_fDistance;
    /* 0x28 */ Toshi::TVector3 m_oTargetPosition;
    /* 0x34 */ unsigned char m_unk34[0x10];
    /* 0x44 */ int m_iZoomLevel;
    /* 0x48 */ int m_iDirection;
    /* 0x4C */ unsigned char m_unk4C[0xC];
    /* 0x58 */ unsigned int m_uiCameraFlags;
    /* 0x5C */ Toshi::TQuaternion m_oDesiredOrientation;
    /* 0x6C */ unsigned char m_unk6C[0x50];
    /* 0xBC */ float m_fProjectionCentreX;
    /* 0xC0 */ unsigned char m_unkC0[0x4];
    /* 0xC4 */ float m_fProjectionCentreY;
    /* 0xC8 */ unsigned char m_unkC8[0x14];
    /* 0xDC */ Toshi::TVector3 m_oFocalPoint;
    /* 0xE8 */ unsigned char m_unkE8[0x18];
    /* 0x100 */ float m_fPitch;
    /* 0x104 */ float m_fRotation;
    /* 0x108 */ unsigned char m_unk108[0x2C];
    /* 0x134 */ float m_fFieldOfView;
    /* 0x138 */ unsigned char m_unk138[0x258];

public:
    void SetFieldOfViewDegrees(float);

public:
    virtual ~ACamera();

protected:
    ACamera(const ACamera& other);

public:
    virtual const Toshi::TVector2& GetAimCursorInScreenCoords() const;
};

#endif
