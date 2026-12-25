// ASteerKinematicsSimple2D (SimJP.exe): a point moving in the ground plane.
#ifndef ASTEERKINEMATICSSIMPLE2D_H
#define ASTEERKINEMATICSSIMPLE2D_H
#include "ASteer.h"

class ASteerFacing;

using Toshi::TClass;
using Toshi::TObject;

class ASteerKinematicsSimple2D : public ASteerKinematics
{
    TOSHI_DECLARE_CLASS(ASteerKinematicsSimple2D)

public:
    ASteerKinematicsSimple2D();

public:
    virtual ~ASteerKinematicsSimple2D();
    virtual const Toshi::TVector3& GetPosition();
    virtual Toshi::TVector3 GetVelocity();
    virtual float GetSpeed();
    virtual float GetDesiredSpeed();
    virtual float GetAngularVelocity();
    virtual const Toshi::TVector3& GetSeekTarget();
    virtual void Halt();
    virtual bool Seek(const Toshi::TVector3& target);
    virtual bool SeekFacing(const Toshi::TVector3& target, const Toshi::TVector3& facing, float distance, float angle);
    virtual void SetFacing(const Toshi::TVector3& facing);
    virtual void SetSpeed(float speed);
    virtual void SetDesiredSpeed(float speed);
    virtual void SetDesiredMovementDir(const Toshi::TVector3& direction);
    virtual void CancelSeekConstant();
    virtual bool IsSeekingConstant();
    virtual ASteerFacing* GetFacing();

private:
    void ProcessMovementToTarget(float deltaTime);

private:
    /* 0x08 */ float m_fSeekConstant;
    /* 0x0C */ float m_fSpeed;
    /* 0x10 */ Toshi::TVector3 m_oPosition;
    /* 0x1C */ Toshi::TVector3 m_oSeekTarget;

public:
    virtual const Toshi::TVector3& GetFacingDir();

public:
    virtual const Toshi::TVector3& GetMovementDir();
public:
    virtual bool Create(Toshi::TVector3 const &, Toshi::TVector3 const &, ASteerTraits const &, float);

public:
    virtual bool Create(ASteer &);

public:
    virtual void ReconstructExactPosition(Toshi::TVector3 &);

public:
    virtual void ReconstructExactFacing(Toshi::TVector3 &);

public:
    virtual void Update(float, AKinematicsObstructionArray *);

public:
    virtual bool SetPosition(const Toshi::TVector3& position);

public:
    virtual void SetSeekConstant(Toshi::TVector3 const &);
};

#endif
