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

extern unsigned char g_8b7130[];

class ASaveData;
class ASecurityCameraComponent : public AUnitComponent
{
public:

    TOSHI_DECLARE_CLASS(ASecurityCameraComponent)

public:
    virtual void GetDinoEnragedState(PPropertyValue& value);
    virtual void GetBreakoutDetectedState(PPropertyValue& value);
    virtual void ModifyBreakoutDetectedState(const PPropertyValue& value);
    virtual void ModifyDinoEnragedState(const PPropertyValue& value);
protected:
    AUnitBuilding* GetOwnerBuilding();
public:
    AVisibleUnit* GetCameraUnit();
    const Toshi::TVector2& CameraFacing();
    virtual void CanChangeDinoEnragedState(bool& visible, bool& enabled);
    virtual void CanChangeBreakoutDetectedState(bool& visible, bool& enabled);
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
    virtual void LookAtTarget(const Toshi::TVector3& target);
    virtual void SetFollowTarget(AUnit* target);

    friend class ATurretComponent;

private:
    /* 0x10 */ int m_iDinoEnragedState;
    /* 0x14 */ int m_iBreakoutDetectedState;
    /* 0x18 */ int m_iCameraLookState;
    /* 0x1C */ unsigned char m_unk1C[8];
    /* 0x24 */ float m_fDSinceLastRandomLook;
    /* 0x28 */ Toshi::TVector3 m_vDesiredFacing3D;
    /* 0x34 */ Toshi::TVector2 m_vDesiredFacing;
    /* 0x3C */ Toshi::TVector2 m_oFacing;
    /* 0x44 */ Toshi::TVector3 m_vTarget;
    /* 0x50 */ unsigned char m_unk50[0xC];
    /* 0x5C */ float m_fYaw;
    /* 0x60 */ float m_fPitch;
    /* 0x64 */ float m_fDLastDinoSearch;
    /* 0x68 */ float m_fMailTimeElapsed;
    /* 0x6C */ float m_fMailTimeElapsed_Breakout;
    /* 0x70 */ float m_fMinMailTime;
    /* 0x74 */ unsigned char m_unk74[8];
    /* 0x7C */ AUnitProxy* m_pCameraProxy;
    /* 0x80 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetProxy;
    /* 0x84 */ float m_fMaxCameraRange;
    /* 0x88 */ unsigned char m_unk88[8];
    /* 0x90 */ bool m_bForceFacingUpdate;
    /* 0x91 */ unsigned char m_unk91[3];

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;

protected:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
};

#endif
