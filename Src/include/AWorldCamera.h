// AWorldCamera (SimJP.exe): the park overview camera.
#ifndef AWORLDCAMERA_H
#define AWORLDCAMERA_H
#include "ACamera.h"

class AGeom;

extern float g_8b61e8;
extern float g_8b61ec;
extern bool g_bCameraClipToWorld;

class AWorldCamera : public ACamera
{
    TOSHI_DECLARE_CLASS(AWorldCamera)

private:

public:
    virtual bool OnCreate();
    virtual const ACamera& operator=(const ACamera& other);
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
    // In-class inline: ARootTask::LoadGameController writes the member directly.
    __declspec(dllexport) void SetInterpFovDirect(bool interpolate)
    {
        m_fInterpFov = static_cast<float>(interpolate);
    }
    void SetZoomLevel(int level);
    virtual void InputZoomOut();
    virtual void InputZoomOut(float amount);
    virtual void InputZoomIn();
    virtual void InputZoomIn(float amount);
    virtual void InputRotateDown();
    virtual void InputRotateUp();
    virtual void InputRotateRight();
    virtual void InputRotateLeft();
    virtual void InputRotateDown(float amount);
    virtual void InputRotateUp(float amount);
    virtual void InputPushDown(float amount);
    virtual void InputRotateRight(float amount);
    virtual void InputRotateLeft(float amount);
    virtual void InputPushLeft(float amount);
    virtual void InputPushRight(float amount);
    virtual void InputPushBackwards(float amount);
    virtual void InputPushForwards(float amount);
protected:
    __declspec(dllexport) virtual float ConstMinAltitude() const { return scm_fMinAlt; }
    virtual float ConstMaxAltitude() const;
    virtual float ConstPushSpeed() const;                       // slot 61
protected:
    float GetTerrainOffset(const Toshi::TVector3& position) const;
    virtual void SetCameraFlags();                              // slot 62
    virtual float GetRotateSpeed() const;                       // slot 63

protected:
    /* 0x370 */ float m_unk370;
    /* 0x374 */ float m_unk374;
    /* 0x378 */ float m_unk378;
    /* 0x37C */ float m_unk37C;
    /* 0x380 */ float m_unk380;
    // The speeds the input handlers set (names invented from those handlers)
    /* 0x384 */ float m_fPushForwardSpeed;
    /* 0x388 */ float m_fPushSidewaysSpeed;
    /* 0x38C */ float m_fRotationSpeed;
    /* 0x390 */ float m_fRotateSpeed;
    /* 0x394 */ float m_unk394;
    /* 0x398 */ float m_unk398;
    /* 0x39C */ float m_unk39C;
    /* 0x3A0 */ float m_unk3A0;
    /* 0x3A4 */ float m_unk3A4;
    /* 0x3A8 */ float m_unk3A8;
    /* 0x3AC */ AGeom* m_unk3AC;
    /* 0x3B0 */ float m_fInterpFov;
    /* 0x3B4 */ float m_fTerrainOffset;
    /* 0x3B8 */ unsigned char m_unk3B8[4];
    /* 0x3BC */ float m_fMaxDistance;
    /* 0x3C0 */ float m_fMinPitch;
    /* 0x3C4 */ unsigned char m_unk3C4[4];
    /* 0x3C8 */ float m_fDefaultDistance;

protected:
    Toshi::TVector3 GetCollisionOffset();
    static bool __stdcall CanCollideWithCamera(AUnit* unit);

public:
    AWorldCamera();
    virtual ~AWorldCamera();

public:
    virtual void InputPushUp(float amount);
public:
    virtual bool OnUpdate(float);

public:
    virtual float ConstMinDistance() const;

public:
    virtual float ConstMaxPitch() const;

public:
    virtual Toshi::TVector3 const & GetPosition() const;

protected:
    virtual void ClipFocalPoint(Toshi::TVector3 &);

private:
    void SetRotationFromDirection(bool);
    void SetZoomFromZoomLevel();

protected:
    static const float scm_fMaxPushSpeed;

private:
    static const float scm_fMinAlt;
};

#endif
