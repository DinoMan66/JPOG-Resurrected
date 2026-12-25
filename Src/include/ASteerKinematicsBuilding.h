// ASteerKinematicsBuilding (SimJP.exe): the steering kinematics of something in a building.
#ifndef ASTEERKINEMATICSBUILDING_H
#define ASTEERKINEMATICSBUILDING_H
#include "TObject.h"
#include "TVector.h"

class ASteerFacing;

using Toshi::TClass;
using Toshi::TObject;

class ASteerKinematicsBuilding : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerKinematicsBuilding)

protected:
    virtual void Imp_SetLockToGround(bool lock);
    virtual float Imp_GetAngularVelocity() const;
    virtual ASteerFacing* Imp_GetFacing();
    virtual const Toshi::TVector3& Imp_GetPosition() const;
    virtual float Imp_GetSpeed() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x4];
    /* 0x08 */ Toshi::TVector3 m_oPosition;
    /* 0x14 */ unsigned char m_unk14[0xC];
    /* 0x20 */ float m_fSpeed;
    /* 0x24 */ bool m_bLockToGround;
};

#endif
