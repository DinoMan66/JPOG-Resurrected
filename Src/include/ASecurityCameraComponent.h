// ASecurityCameraComponent (SimJP.exe): the camera of a security post.
#ifndef ASECURITYCAMERACOMPONENT_H
#define ASECURITYCAMERACOMPONENT_H
#include "AAccessorTable.h"
#include "AUnitComponent.h"
#include "AUnit.h"
#include "TVector.h"
#include "TManagedPtr.h"

class AAccessorTable;
class AUnit;
class AUnitBuilding;
class AVisibleUnit;
class PPropertyValue;

extern AAccessorTable g_8b7130;
extern float g_8c4ca0;
extern float g_8c4c9c;

class ASaveData;
class AUnitDinosaur;

class ALocator;

class ASecurityCameraComponent : public AUnitComponent
{
public:
    void ShowCameraAttachment();
    enum DinoState { };
    enum DinoType { };

public:

    TOSHI_DECLARE_CLASS(ASecurityCameraComponent)

public:
    ASecurityCameraComponent();
    virtual ~ASecurityCameraComponent();

protected:
    AUnitBuilding* GetOwnerBuilding();
public:
    AVisibleUnit* GetCameraUnit();
    const Toshi::TVector2& CameraFacing();
protected:
    void ResetMinMailTimeElapsed_Breakout();
    bool HasMinMailTimeElapsed_Breakout();
    void ResetMinMailTimeElapsed();
    bool HasMinMailTimeElapsed();
public:
    void ForceFacingUpdate(bool force);
    void SetMaxCameraRange(const float& range);
    static AAccessorTable* StaticGetAccessorTable();

protected:

    friend class ATurretComponent;
    friend class ASecurityCameraState;

private:
    /* 0x10 */ int m_iDinoEnragedState;
    /* 0x14 */ int m_iBreakoutDetectedState;
    /* 0x18 */ int m_iCameraLookState;
    /* 0x1C */ float m_fVisionRangeSquared;
    /* 0x20 */ float m_fVisionRange;             // name: string "VisionRange"
    /* 0x24 */ float m_fDSinceLastRandomLook;
    /* 0x28 */ Toshi::TVector3 m_vDesiredFacing3D;
    /* 0x34 */ Toshi::TVector2 m_vDesiredFacing;
    /* 0x3C */ Toshi::TVector2 m_oFacing;
    /* 0x44 */ Toshi::TVector3 m_vTarget;
    /* 0x50 */ Toshi::TVector3 m_oLocatorForward;
    /* 0x5C */ float m_fYaw;
    /* 0x60 */ float m_fPitch;
    /* 0x64 */ float m_fDLastDinoSearch;
    /* 0x68 */ float m_fMailTimeElapsed;
    /* 0x6C */ float m_fMailTimeElapsed_Breakout;
    /* 0x70 */ float m_fMinMailTime;
    /* 0x74 */ float m_unk74;
    /* 0x78 */ ALocator* m_pLocator;             // name: string "LocatorName"
    /* 0x7C */ Toshi::TManagedPtr<AUnitProxy> m_pCameraProxy;
    /* 0x80 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetProxy;
    /* 0x84 */ float m_fMaxCameraRange;
    /* 0x88 */ float m_fFollowTargetRange;       // name: string "FollowTargetRange"
    /* 0x8C */ int m_unk8C;
    /* 0x90 */ bool m_bForceFacingUpdate;
    /* 0x91 */ unsigned char m_unk91[3];

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;
    static float m_fVisitorSecurityDelta;
    static float m_fVisitorSecurityOffset;

protected:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    // virtual functions in the original vtable order
public:
    virtual bool AlertBreakout(const Toshi::TVector2&, const Toshi::TManagedPtr<AUnitProxy>&);
    virtual void GetBreakoutDetectedState(PPropertyValue& value);
    virtual void CanChangeBreakoutDetectedState(bool& visible, bool& enabled);
    virtual void ModifyBreakoutDetectedState(const PPropertyValue& value);
    virtual void CanViewCameraVision(bool&, bool&);
    virtual void ViewCameraVision(const PPropertyValue&);
    virtual void GetDinoEnragedState(PPropertyValue& value);
    virtual void CanChangeDinoEnragedState(bool& visible, bool& enabled);
    virtual void ModifyDinoEnragedState(const PPropertyValue& value);
protected:
    virtual AUnit* FindVisitorInArea();
    virtual Toshi::TVector3 GetRandomLookAtTarget();
    virtual AUnitDinosaur* ScanForSickOrEnragedDino(DinoState&, DinoType, bool, bool);
    virtual void LookAtTarget(const Toshi::TVector3& target);
    virtual void SetFollowTarget(AUnit* target);
    virtual void UpdateLookAt(float);
    virtual void UpdateVisitorSecurity();
    virtual void CreateCameraObject();

public:
    void HideCameraAttachment();

public:
    virtual void Initialise(AUnit &, PProperties const *);

public:
    virtual void OnPostCreate();

protected:
    virtual void PostDeserialiseLink();
};

#endif
