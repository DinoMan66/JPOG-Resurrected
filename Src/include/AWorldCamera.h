// AWorldCamera (SimJP.exe): the park overview camera.
#ifndef AWORLDCAMERA_H
#define AWORLDCAMERA_H
#include "ACamera.h"

extern float g_8b61e8;
extern float g_8b61ec;
extern bool g_bCameraClipToWorld;

class AWorldCamera : public ACamera
{
    TOSHI_DECLARE_CLASS(AWorldCamera)

private:
    void f528ce0(int rotateRight);
    void f528d30();

public:
    virtual bool OnCreate();
    virtual float ConstMaxDistance() const;
    virtual bool ConstClipToWorld() const;
    virtual float ConstMinPitch() const;
    virtual float ConstDefaultDistance() const;
    virtual float ConstDefaultPitch() const;
    virtual float ConstRotationAccelerationAngle() const;
    virtual float ConstRotationMaxVelocity() const;
    virtual float ConstTerrainOffset() const;
    int GetDirection();
    int GetZoomLevel();
    void SetInterpFovDirect(bool interpolate);
    void SetZoomLevel(int level);
    virtual void InputZoomOut();
    virtual void InputZoomIn();
    virtual void InputZoomIn(float amount);
    virtual void InputRotateDown();
    virtual void InputRotateUp();
    virtual void InputRotateRight();
    virtual void InputRotateLeft();
    virtual void InputRotateDown(float amount);
    virtual void InputRotateUp(float amount);
    virtual void InputPushDown(float amount);
protected:
    virtual float ConstMinAltitude() const;
    virtual float ConstMaxAltitude() const;

protected:
    /* 0x390 */ float m_fRotateSpeed;
    /* 0x394 */ unsigned char m_unk394[0x1C];
    /* 0x3B0 */ float m_fInterpFov;
    /* 0x3B4 */ float m_fTerrainOffset;
    /* 0x3B8 */ unsigned char m_unk3B8[4];
    /* 0x3BC */ float m_fMaxDistance;
    /* 0x3C0 */ float m_fMinPitch;
    /* 0x3C4 */ unsigned char m_unk3C4[4];
    /* 0x3C8 */ float m_fDefaultDistance;

protected:
    static bool __stdcall CanCollideWithCamera(AUnit* unit);

public:
    virtual ~AWorldCamera();

public:
    virtual void InputPushUp(float amount);
};

#endif
