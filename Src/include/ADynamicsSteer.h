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
    __declspec(dllexport) bool IsAtRest()
    {
        return m_oDynamics.IsAtRest();
    }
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
    /* 0x84 */ bool m_bUnk84;                    // the unit goes back to its usual steering when it is at rest (Imp_Update)
    /* 0x85 */ unsigned char m_unk85[3];
    /* 0x88 */ Toshi::TVector3 m_oPositionOffset;
public:
    virtual void GetPosition(Toshi::TVector3 &);

public:
    virtual Toshi::TVector3 GetPosition();

public:
    virtual void SetVelocity(Toshi::TVector3 const &);

protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_Create(ASteer &, int);

protected:
    virtual bool Imp_Create(ASteerTraits const &, Toshi::TVector3 const &, int);
};

#endif
