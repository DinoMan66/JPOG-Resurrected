// AFreeCamera (SimJP.exe): the freely flying camera.
#ifndef AFREECAMERA_H
#define AFREECAMERA_H
#include "AWorldCamera.h"

extern float g_8b6548;
extern float g_8b654c;

class __declspec(dllexport) AFreeCamera : public AWorldCamera
{
    TOSHI_DECLARE_CLASS(AFreeCamera)

public:
    virtual const ACamera& operator=(const ACamera& other);
    AFreeCamera();
    void SetLockHeight(bool lock);
    virtual bool OnCreate();
    virtual float ConstMaxPitch() const;
    virtual float ConstMinPitch() const;
    virtual float ConstDefaultDistance() const;
    virtual float ConstMinDistance() const;
    virtual float ConstMaxDistance() const;
    virtual const Toshi::TQuaternion& GetOrientation() const;
    virtual void InputZoomOut();
    virtual void InputZoomIn();
    virtual void InputRotateDown();
    virtual void InputRotateUp();
    virtual void InputRotateRight();
    virtual void InputRotateLeft();
    virtual void InputPushDown(float amount);
    virtual void InputPushUp(float amount);
    virtual void SetFacing(const Toshi::TVector3& facing);
    virtual void InputZoomOut(float amount);
    virtual void InputZoomIn(float amount);
    virtual void InputRotateDown(float amount);
    virtual void InputRotateUp(float amount);
    virtual void InputRotateRight(float amount);
    virtual void InputRotateLeft(float amount);
    virtual void InputPushLeft(float amount);
protected:
    virtual float ConstMinAltitude() const;
    virtual float ConstMaxAltitude() const;

    /* 0x3CC */ bool m_bLockHeight;

public:
    virtual ~AFreeCamera();
public:
    virtual void InputPushForwards(float);

public:
    virtual void InputPushBackwards(float);

public:
    virtual void InputPushRight(float);
};

#endif
