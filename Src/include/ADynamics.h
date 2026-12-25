// ADynamics (SimJP.exe): the small rigid body simulation used for tumbling units.
#ifndef ADYNAMICS_H
#define ADYNAMICS_H
#include "TObject.h"
#include "TVector.h"
#include "TManagedPtr.h"

class AUnitProxy;

class ASaveData;

using Toshi::TClass;
using Toshi::TObject;

class ADynamics : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADynamics)

public:
    ADynamics();
    ~ADynamics();
    __declspec(dllexport) bool IsAtRest()
    {
        return m_bAtRest;
    }
    const Toshi::TQuaternion& CurrentOrientation();
    void UseIntegration_RungeKutter();
    void UseIntegration_Euler();
    void TumbleEffect_EmitDust(bool enable);
    void SetYawSpeedToVelocityRatio(const float& value);
    void SetRollSpeedToVelocityRatio(const float& value);
    void SetYawSpeedBase(const float& value);
    void SetRollSpeedBase(const float& value);
    void SetFriction(const float& friction);
    void SetBounceFactor(const float& factor);
    void StartTumbleEffect(const Toshi::TVector3& velocity);
    void SetCollisionRadius(const float& radius);
    void SetEuler(const float& yaw, const float& roll);
    void SetCurrentVelocity(const Toshi::TVector3& velocity);
    void SetCurrentPosition(const Toshi::TVector3& position);
    void SetCurrentOrientation(const Toshi::TQuaternion& orientation);
    void Initialise();

    // read directly by ADynamicsSteer
    /* 0x04 */ Toshi::TManagedPtr<AUnitProxy> m_oUnitProxy;
    /* 0x08 */ unsigned int m_uiFlags;
    /* 0x0C */ int m_iState;
    /* 0x10 */ Toshi::TVector3 m_oVelocity;
    /* 0x1C */ float m_fYaw;
    /* 0x20 */ float m_fRoll;
    /* 0x24 */ Toshi::TQuaternion m_oOrientation;
    /* 0x34 */ Toshi::TVector3 m_oPosition;
    /* 0x40 */ Toshi::TVector3 m_oNextPosition;
    /* 0x4C */ float m_fCollisionRadius;
    /* 0x50 */ float m_fBounceFactor;
    /* 0x54 */ float m_fFriction;
    /* 0x58 */ float m_fRollSpeedBase;
    /* 0x5C */ float m_fYawSpeedBase;
    /* 0x60 */ float m_fRollSpeedRatio;
    /* 0x64 */ float m_fYawSpeedRatio;
    /* 0x68 */ bool m_bAtRest;

public:
    bool Serialise(ASaveData&);

public:
    bool Deserialise(ASaveData&);

public:
    const Toshi::TVector3& CurrentPosition();
protected:
    virtual bool UpdateTumbleEffect(float, bool &, bool &);

public:
    bool OnUpdate(float deltaTime);

protected:
    virtual bool UpdateTumbleEffect_Integrate(float);

protected:
    virtual void Effect_EmitDust(Toshi::TVector3 const &);
};

#endif
