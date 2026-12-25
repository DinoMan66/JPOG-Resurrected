// AStationarySteer (SimJP.exe): steering of units that never move.
#ifndef ASTATIONARYSTEER_H
#define ASTATIONARYSTEER_H
#include "ASteer.h"

class AStationarySteer : public ASteer
{
    TOSHI_DECLARE_CLASS(AStationarySteer)

public:
    AStationarySteer();
    virtual ~AStationarySteer();

    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_ChangedLOD(int);
    virtual void Imp_Draw();
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3&);
    virtual bool Imp_Command_SeekDrive(unsigned char);
    virtual bool Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool);
    virtual bool Imp_Command_MaintainDistance(AUnit&, float);
    virtual bool Imp_Command_SetAvoidUnit(AUnit&, float, bool);
    virtual bool Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool);
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Update(float);
    virtual bool IsAvoidanceSteer();
    virtual void SetDesiredSpeed(float);
    virtual float GetSpeedFromModifier(float);
    virtual bool SetSeekOffset(float);
    virtual float GetAngularVelocity();
    virtual float GetSpeedRatio();
    virtual void SetSpeed(float);
    virtual float GetSpeed();
    virtual void GetMovementDir(Toshi::TVector3& direction);
    virtual void GetVelocity(Toshi::TVector3& velocity);
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void SetPosition(Toshi::TVector3& position);
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual void GetPosition(Toshi::TVector3& position);
    virtual Toshi::TVector3 GetMovementDir();
    virtual Toshi::TVector3 GetVelocity();
    virtual Toshi::TVector3 GetFacingDir();
    virtual Toshi::TVector3 GetPosition();
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_SetPosition(const Toshi::TVector3& position);
    virtual void Imp_ClearTarget();
    virtual float Imp_GetCollisionRadius();

private:
    /* 0x18 */ Toshi::TVector3 m_oPosition;
    /* 0x24 */ Toshi::TVector3 m_oFacing;

public:
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);
public:
    virtual bool Imp_Create(ASteer &, int);

public:
    virtual bool Imp_Create(ASteerTraits const &, Toshi::TVector3 const &, int);
};

#endif
