// ADebugCamera (SimJP.exe): the free camera of the debug build.
#ifndef ADEBUGCAMERA_H
#define ADEBUGCAMERA_H
#include "ACamera.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ADebugCamera : public ACamera
{
    TOSHI_DECLARE_CLASS(ADebugCamera)

public:
    virtual bool OnCreate();
    virtual float ConstTerrainOffset() const;
    virtual float ConstRotationMaxVelocity() const;
    virtual float ConstRotationAccelerationAngle() const;
    virtual float ConstDefaultPitch() const;
    virtual float ConstDefaultDistance() const;
    virtual float ConstMaxPitch() const;
    virtual float ConstMinPitch() const;
    virtual bool ConstClipToWorld() const;
    virtual float ConstMinDistance() const;
    virtual void InputZoomOut(float amount);
    virtual void InputZoomIn(float amount);
    virtual void InputRotateDown(float amount);
    virtual void InputRotateUp(float amount);
    virtual void InputRotateRight(float amount);
    virtual void InputRotateLeft(float amount);
protected:
public:
    virtual float ConstMaxAltitude() const;
protected:
public:
    virtual float ConstMinAltitude() const;
protected:
    virtual void SetCameraFlags();

public:
    ADebugCamera();
    ADebugCamera(const ADebugCamera& other);
    const ACamera& operator=(const ACamera& other);
    virtual ~ADebugCamera();

public:
    float ConstMaxDistance() const;
public:
    virtual void InputPushForwards(float);

public:
    virtual void InputPushBackwards(float);

public:
    virtual void InputPushRight(float);

public:
    virtual void InputPushLeft(float);

public:
    virtual void InputPushUp(float);

public:
    virtual void InputPushDown(float);
};

#endif
