// ATacMapCamera (SimJP.exe): the camera of the tactical map.
#ifndef ATACMAPCAMERA_H
#define ATACMAPCAMERA_H
#include "AWorldCamera.h"

using Toshi::TClass;
using Toshi::TObject;

class __declspec(dllexport) ATacMapCamera : public AWorldCamera
{
    TOSHI_DECLARE_CLASS(ATacMapCamera)

public:
    virtual const ACamera& operator=(const ACamera& other);
    ATacMapCamera();

private:
    void BackupVariables();
public:
    virtual bool OnCreate();
    virtual void InputZoomOut();
    virtual void InputZoomIn();
    virtual void InputRotateDown();
    virtual void InputRotateUp();
    virtual void InputRotateRight();
    virtual void InputRotateLeft();
    virtual void InputRotateDown(float amount);
    virtual void InputRotateUp(float amount);
    virtual void InputRotateRight(float amount);
    virtual void InputRotateLeft(float amount);
    virtual void InputPushDown(float amount);
    virtual float ConstMaxDistance() const;
    virtual float ConstDefaultPitch() const;
    void ZoomOutTo(float zoom);
    void SetZoomLevel(int level);
    int GetZoomLevel();
    void ResetVariables();
    bool IsPitchAtMax();
    void SettMaxDistance(float distance);
    void Reset();
    int GetDirection();
    void SetUpdateModifier(float modifier);

protected:
    static const float scm_fRotateSpeed;

protected:
    static const float scm_fPushSpeed;

private:
    /* 0x3CC */ float m_fMaxDistance;
    /* 0x3D0 */ float m_fUpdateModifier;
    /* 0x3D4 */ unsigned char m_unk3D4[8];
    /* 0x3DC */ bool m_unk3DC;
    /* 0x3DD */ bool m_bZoomingOut;
    /* 0x3DE */ unsigned char m_unk3DE[2];
    /* 0x3E0 */ float m_fZoomTarget;
    /* 0x3E4 */ bool m_unk3E4;

public:
    virtual ~ATacMapCamera();

public:
    virtual void InputPushUp(float amount);

private:
    /* 0x3E8 */ int m_unk3E8[18]; // not recovered yet
public:
    virtual bool OnUpdate(float);

public:
    virtual void InputPushForwards(float);

public:
    virtual void InputPushBackwards(float);

public:
    virtual void InputPushRight(float);

public:
    virtual void InputPushLeft(float);

public:
    bool HasFinished();
};

#endif
