// ADynamicsSteer (SimJP.exe): steering driven by the physics simulation.
#ifndef ADYNAMICSSTEER_H
#define ADYNAMICSSTEER_H
#include "ASteer.h"
#include "ADynamics.h"

class ADynamicsSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ADynamicsSteer)

public:
    ADynamicsSteer();
    virtual ~ADynamicsSteer();

public:
    bool IsAtRest();
    void SetFriction(float friction);
    void SetBounceFactor(float factor);
    void SetYawSpeedRatio(float ratio);
    void SetRollSpeedRatio(float ratio);
    void SetYawSpeedBase(float speed);
    void SetRollSpeedBase(float speed);

public:
    virtual void SetPositionOffset(const Toshi::TVector3& offset);
    virtual void GetOrientation(Toshi::TQuaternion& orientation);
    virtual bool HasQuaternionOrientation();
    virtual float GetSpeed();
    virtual float GetSpeedRatio();
    virtual float GetAngularVelocity();
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetFacingDir();
    virtual void SetFacingDir(Toshi::TVector3&);
    virtual void SetPosition(Toshi::TVector3& position);

private:
    /* 0x18 */ ADynamics m_oDynamics;
    /* 0x84 */ unsigned char m_unk84[4];
    /* 0x88 */ Toshi::TVector3 m_oPositionOffset;
};

#endif
