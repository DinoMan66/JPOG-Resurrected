// ACamera (SimJP.exe): base class of the game cameras.
#ifndef ACAMERA_H
#define ACAMERA_H
#include "TTask.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class AUnit;
class ASaveData;

class ACamera : public Toshi::TTask
{
    friend class AMiniRgrAttackState;
    TOSHI_DECLARE_CLASS(ACamera)

public:
    enum FLAGS { };
    struct AShakeData;

    ACamera();
public:
    // Declared in vtable slot order; the slots of the camera are listed on the right. Overloads take
    // their slots in reverse declaration order.
    virtual bool OnCreate();                                                    // 5
    virtual bool OnUpdate(float deltaTime);                                     // 6
    virtual void GotoMaxHeight();                                               // 13
    virtual void CopyFromPrevious(ACamera& previous);
    virtual AUnit* GetFollowUnit();                                             // 15
    virtual void SetFollowDistance();
    virtual void StopAllInterpolations();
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
    virtual void InputShake(const AShakeData& shake);                           // 36
    virtual void AddShake(const AShakeData& shake, bool replace);
    virtual void UpdateShake(float deltaTime);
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
    virtual const ACamera& operator=(const ACamera& other);                    // 51
    virtual const Toshi::TVector3& GetPosition() const;
    virtual const Toshi::TQuaternion& GetOrientation() const;                   // 53
    virtual int GetTargetSelectionType() const;                                 // 54
    virtual void GetTargetPosition(Toshi::TVector3& position) const;
    virtual void GetTargetRay(Toshi::TVector3& origin, Toshi::TVector3& direction) const;
    virtual const Toshi::TVector2& GetAimCursorInScreenCoords() const;          // 57
    virtual bool Serialise(ASaveData& saveData);                                // 58
    virtual bool Deserialise(ASaveData& saveData);
protected:
    virtual void ClipFocalPoint(Toshi::TVector3& point);                        // 60
protected:
    void SetRotationDirect(float rotation);
    void SetPitchDirect(float pitch);
    void SetFPAboveTerrain(bool enable);
    void SetLockDefaultPitch(bool enable);
    void SetDefaultValues();
    void SetFlag(FLAGS flag, bool enable);
    const Toshi::TQuaternion& GetDesiredOrientation() const;
    void IncreaseDistance(float amount);
    void RotateVPUp(float amount);
    void RotateVPRight(float amount);
    bool GetFlag(FLAGS flag) const;
    // name: guess (MoveForwardsHorizontal and MoveRightHorizontal move m_oTargetPosition when it is set)
    bool IsMovingToTarget() const
    {
        return (m_uiCameraFlags & 1) != 0;
    }
public:
    static const float DEFAULT_FIELDOFVIEW;
    static const Toshi::TVector3 START_POSITION;
    static void __stdcall GetGuiScreenSize(Toshi::TVector2& size);
    void SetDistance(float distance, bool snap);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) float GetFieldOfView() const
    {
        return m_fFieldOfView;
    }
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

    /* 0x24 */ float m_fDistance;
    /* 0x28 */ Toshi::TVector3 m_oTargetPosition;
    /* 0x34 */ float m_fTargetDistance;                     // name: caller (StopAllInterpolations)
    /* 0x38 */ float m_afEulerShake[3];          // name: string "EulerShake"
    /* 0x44 */ int m_iZoomLevel;
    /* 0x48 */ int m_iDirection;
    /* 0x4C */ Toshi::TVector3 m_unk4C;
    /* 0x58 */ unsigned int m_uiCameraFlags;
    /* 0x5C */ Toshi::TQuaternion m_oDesiredOrientation;
    /* 0x6C */ mutable Toshi::TQuaternion m_oPreviousOrientation;   // name: guess (SetFacing sets it with the others)
    /* 0x7C */ Toshi::TQuaternion m_oTargetOrientation;     // name: caller (StopAllInterpolations)
    /* 0x8C */ Toshi::TQuaternion m_oStartOrientation;      // name: caller (SetRotation)
    /* 0x9C */ float m_fOrientationProgress;                // name: caller (SetRotation)
    /* 0xA0 */ mutable Toshi::TVector3 m_oDesiredPosition; // name: string "DesiredPosition"
    /* 0xAC */ Toshi::TVector3 m_oActualPosition; // name: string "ActualPosition"
    /* 0xB8 */ float m_fDesiredProjectionCentreX; // name: string "DesiredProjectionCentreX"
    /* 0xBC */ float m_fProjectionCentreX;
    /* 0xC0 */ float m_fDesiredProjectionCentreY; // name: string "DesiredProjectionCentreY"
    /* 0xC4 */ float m_fProjectionCentreY;
    /* 0xC8 */ float m_fTargetProjectionCentreX;            // name: caller (SetProjectionCentre)
    /* 0xCC */ float m_fTargetProjectionCentreY;            // name: caller (SetProjectionCentre)
    /* 0xD0 */ float m_fStartProjectionCentreX;             // name: caller (SetProjectionCentre)
    /* 0xD4 */ float m_fStartProjectionCentreY;             // name: caller (SetProjectionCentre)
    /* 0xD8 */ float m_fProjectionCentreProgress;           // name: caller (SetProjectionCentre)
    /* 0xDC */ Toshi::TVector3 m_oFocalPoint;
    /* 0xE8 */ unsigned char m_unkE8[0xC];
    /* 0xF4 */ Toshi::TVector3 m_oStartFocalPoint;          // name: caller (SetFocalPoint)
    /* 0x100 */ float m_fPitch;
    /* 0x104 */ float m_fRotation;
    /* 0x108 */ int m_unk108;
    /* 0x10C */ float m_afStartEuler[3];         // name: string "StartEuler"
    /* 0x118 */ float m_fStartDistance;          // name: string "StartDistance"
    /* 0x11C */ float m_fStartAltitude;          // name: string "StartAltitude"
    /* 0x120 */ float m_fFocalPointProgress;                // name: caller (SetFocalPoint)
    /* 0x124 */ float m_fDistanceInterp;         // name: string "DistanceInterp"
    /* 0x128 */ float m_fRotationInterp;         // name: string "RotationInterp"
    /* 0x12C */ float m_fPitchProgress;                     // name: caller (SetPitch)
    /* 0x130 */ float m_fRotationVelocity;       // name: string "RotationVelocity"
    /* 0x134 */ float m_fFieldOfView;
    /* 0x138 */ unsigned char m_unk138[0x234];
    /* 0x36C */ int m_unk36C;

public:
    void SetFieldOfViewDegrees(float);

public:
    virtual ~ACamera();

protected:
    ACamera(const ACamera& other);


public:
    void SetRotation(float rotation, bool bUnk1, bool bUnk2);

public:
    void GetFacing(Toshi::TVector3& facing) const;
    void GetHorizontalForward(Toshi::TVector3 &) const;

public:
    static void __stdcall GetRenderScreenSize(Toshi::TVector2 &);

public:
    float GetWideScreenMarginInGuiCoords() const;
    float GetWideScreenMargin() const;
public:
    void SetFocalPoint(const Toshi::TVector3& point, bool immediate);

public:
    void SetPitch(float, bool);
    void SetFacing(Toshi::TVector3 const &);
    void SetFacing(Toshi::TQuaternion const &);

protected:
    void MoveRightHorizontal(float);

public:
    void SetProjectionCentre(float, float, bool);
    float GetRotation();
    float GetPitch();
    void SetAltitude(float, bool);
    static void __stdcall ConvertGuiScreenToRenderScreen(Toshi::TVector2 const &, Toshi::TVector2 &);
    static void __stdcall ConvertRenderScreenToGuiScreen(Toshi::TVector2 const &, Toshi::TVector2 &);
    void GetHorizontalRight(Toshi::TVector3 &) const;

protected:
    void MoveForwardsHorizontal(float);
    void MoveUp(float);

protected:
    const Toshi::TVector3& GetDesiredPosition() const;
};

#endif
