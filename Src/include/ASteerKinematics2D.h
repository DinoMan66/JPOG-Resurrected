// ASteerKinematics2D (SimJP.exe): ground movement with a facing.
#ifndef ASTEERKINEMATICS2D_H
#define ASTEERKINEMATICS2D_H
#include "ASteer.h"

using Toshi::TClass;
using Toshi::TObject;

class ASteerKinematics2D : public ASteerKinematics
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data, const ASteerTraits& traits);

    TOSHI_DECLARE_CLASS(ASteerKinematics2D)

public:
    ASteerKinematics2D();

public:
    virtual const Toshi::TVector3& GetPosition();
    virtual const Toshi::TVector3& GetFacingDir();
    virtual const Toshi::TVector3& GetMovementDir();
    virtual float GetDesiredSpeed();
    virtual float GetAngularVelocity();
    virtual const Toshi::TVector3& GetSeekTarget();
    virtual void Halt();
    virtual Toshi::TVector3 GetVelocity();
    virtual void SetFacing(const Toshi::TVector3& facing);
    virtual void SetSpeed(float speed);
    virtual void SetDesiredSpeed(float speed);
    virtual bool SetSeekOffset(float offset);
    virtual void CancelSeekConstant();
    virtual bool IsSeekingConstant();

private:
    /* 0x08 */ Toshi::TVector3 m_oPosition;
    /* 0x14 */ Toshi::TVector3 m_oFacing;
    /* 0x20 */ float m_fSpeed;
    /* 0x24 */ float m_fDesiredSpeed;
    /* 0x28 */ Toshi::TVector3 m_oDesiredMovementDir;
    /* 0x34 */ float m_fRemainingDelta;
    /* 0x38 */ unsigned char m_ucFlags;
    /* 0x3C */ float m_fSeekOffset;
    /* 0x40 */ Toshi::TVector3 m_oSeekTarget;

public:
    virtual void SetPinnedPosition(bool pinned);
    virtual void SetLockToGround(bool lock);
    virtual void SetDesiredMovementDir(const Toshi::TVector3& direction);
    virtual bool SetPosition(const Toshi::TVector3& position);

public:
    virtual float GetSpeed();

public:
    virtual ~ASteerKinematics2D();
public:
    virtual bool Create(Toshi::TVector3 const &, Toshi::TVector3 const &, ASteerTraits const &, float);

public:
    virtual bool Create(ASteer &);

public:
    virtual bool IsFacingAtDesiredFacing();

public:
    virtual void Update(float, AKinematicsObstructionArray *);

public:
    virtual bool Seek(Toshi::TVector3 const &);

public:
    virtual bool SeekFacing(Toshi::TVector3 const &, Toshi::TVector3 const &, float, float);

public:
    virtual void SetSeekConstant(Toshi::TVector3 const &);
};

#endif
