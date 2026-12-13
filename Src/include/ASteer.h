// ASteer (SimJP.exe): base class of every unit steering behaviour. The public commands forward to
// private Imp_ virtuals that the steering classes override. Virtuals are declared in the order of
// the original vtable (slots 3 to 79).
#ifndef ASTEER_H
#define ASTEER_H
#include "TObject.h"
#include "TVector.h"
#include "AUnit.h"

class AActionPoint;
class ARoadPoint;
class ARoadSegment;
class ASaveData;
class ASteerInteraction;
class AUnitBuilding;
namespace Toshi {
class TQuaternion;
}

using Toshi::TClass;
using Toshi::TObject;

class ASteerTraits
{
public:
    /* 0x04 */ float m_unk04;
    /* 0x08 */ float m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;
    /* 0x14 */ unsigned char m_unk14[0xC];
    /* 0x20 */ float m_unk20;

public:
    virtual ~ASteerTraits();
};

#include "AInteriorNetworkNames.h"

class ASteer;
class AKinematicsObstructionArray;

class ASteerKinematics : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerKinematics)

public:
    virtual bool Serialise(ASaveData& data);                                    // 3
    virtual bool Deserialise(ASaveData& data, const ASteerTraits& traits);
    // Overloads take their slots in reverse declaration order.
    virtual bool Create(ASteer& steer);
    virtual bool Create(const Toshi::TVector3& position, const Toshi::TVector3& facing,
                        const ASteerTraits& traits, float speed);
    virtual const Toshi::TVector3& GetPosition();                               // 7
    virtual Toshi::TVector3 GetVelocity();
    virtual const Toshi::TVector3& GetFacingDir();
    virtual const Toshi::TVector3& GetMovementDir();
    virtual float GetSpeed();
    virtual float GetDesiredSpeed();
    virtual float GetAngularVelocity();
    virtual const Toshi::TVector3& GetSeekTarget();
    virtual bool IsFacingAtDesiredFacing();
    virtual void ReconstructExactPosition(Toshi::TVector3& position);
    virtual void ReconstructExactFacing(Toshi::TVector3& facing);
    virtual void Halt();
    virtual void Update(float deltaTime, AKinematicsObstructionArray* obstructions);
    virtual bool Seek(const Toshi::TVector3& target);
    virtual bool SeekFacing(const Toshi::TVector3& target, const Toshi::TVector3& facing,
                            float a, float b);
    virtual bool SetPosition(const Toshi::TVector3& position);                  // 22
    virtual void SetFacing(const Toshi::TVector3& facing);
    virtual void SetSpeed(float speed);
    virtual void SetDesiredSpeed(float speed);
    virtual void SetDesiredMovementDir(const Toshi::TVector3& direction);
    virtual void SetLockToGround(bool lock);
    virtual void SetPinnedPosition(bool pinned);
    virtual void SetMaxTurnRate(float rate);
    virtual float GetMaxTurnRate();
    virtual bool SetSeekOffset(float offset);                                   // 31
    virtual void SetSeekConstant(const Toshi::TVector3& target);
    virtual void CancelSeekConstant();
    virtual bool IsSeekingConstant();

    float GetSpeedRatio();
    void SetFullSpeed();
    float GetSpeedFromModifier(float modifier);
    const ASteerTraits& GetTraits();

    /* 0x04 */ ASteerTraits* m_pTraits;

public:
    virtual ~ASteerKinematics();
};

class ASteer : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteer)

    enum ASteerType { };

    struct SteerEvent
    {
        int m_iType;
    };

    static void __stdcall ToggleDebugFlag(unsigned int flag);
    static void __stdcall SetDebugFlag(unsigned int flag, bool enable);

    ASteer();
    virtual ~ASteer();
    void SetToCurrentFullSpeed();
    void SetToCurrentFullDesiredSpeed();
    float GetCurrentFullSpeed();
    float GetSpeedModifier() const;
    bool SetSpeedModifier(float modifier);
    Toshi::TEmitter<ASteer, SteerEvent>& GetSteerEvent();
    AUnit& GetParentUnit() const;
    const ARoadPoint* GetNextRoadPoint() const;
    const ARoadSegment* GetCurrentRoadSegment() const;
    const ARoadPoint* GetCurrentRoadPoint() const;
    void RoadPointInvalidated(const ARoadPoint* roadPoint);
    void RoadSegmentInvalidated(const ARoadSegment* roadSegment);
    bool IsOnRoadSegment(const ARoadSegment& roadSegment) const;
    AUnitBuilding* GetCurrentlyInsideBuilding() const;
    bool IsInBuilding(const AUnit& building) const;
    void SetLockToGround(bool lock);
    __declspec(dllexport) void StopSteeringEffect()
    {
        Imp_StopSteeringEffect();
    }
    __declspec(dllexport) void StartSteeringEffect()
    {
        Imp_StartSteeringEffect();
    }
    void SetFacing(const Toshi::TVector3& facing);
    float GetCollisionRadius();
    void Draw();
    __declspec(dllexport) void ClearTarget()
    {
        Imp_ClearTarget();
    }
    bool Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type);
    bool Command_SetTargetRoadSegment(ARoadSegment& roadSegment);
    bool Command_DisconnectFromRoadNetwork();
    bool Command_ConnectToRoadNetwork(ARoadPoint& roadPoint);
    bool Command_SetPushed(const Toshi::TVector3& direction, float force);
    __declspec(dllexport) bool Command_FaceDirection(const Toshi::TVector3& direction)
    {
        return Imp_Command_FaceDirection(direction);
    }
    bool Command_SeekDrive(unsigned char drive);
    bool Command_SeekActionPoint(const AUnit& unit, const AActionPoint& actionPoint, bool flag);
    bool Command_MaintainDistance(AUnit& unit, float distance);
    bool Command_SetAvoidUnit(AUnit& unit, float distance, bool flag);
    bool Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3);
    bool Command_None();
    __declspec(dllexport) bool Command_StandStill()
    {
        return Imp_Command_StandStill();
    }
    bool Command_SeekRandomly();
    bool Command_WanderLines();
    __declspec(dllexport) bool Command_WanderPathfindingSpecific()
    {
        return Imp_Command_WanderPathfindingSpecific();
    }
    __declspec(dllexport) bool Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing)
    {
        return Imp_Command_SetTargetPoint(point, facing);
    }
    __declspec(dllexport) bool HasArrived() const
    {
        return Imp_HasArrived();
    }
    bool Update(float deltaTime);

    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);        // 3
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);
    virtual void PostDeserialiseLink();
    virtual ASteerType GetVehicleType();
    virtual void SetVehicleType(ASteerType type);
    virtual void Command_Elevate(float amount);
    virtual void Command_Rotate(float amount);
    virtual void Command_Translate(const Toshi::TVector2& amount);
    virtual void SetPosition(Toshi::TVector3& position);
    virtual AUnit* GetTargetedUnit() const;                                     // 12
    virtual Toshi::TVector3 GetPosition();
    virtual void GetPosition(Toshi::TVector3& position);
    virtual Toshi::TVector3 GetFacingDir();
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetVelocity();
    virtual void GetVelocity(Toshi::TVector3& velocity);
    virtual Toshi::TVector3 GetMovementDir();
    virtual void GetMovementDir(Toshi::TVector3& direction);
    virtual float GetSpeed();                                                   // 21
    virtual const ASteerTraits& GetTraits();
    virtual float GetSpeedRatio();
    virtual float GetAngularVelocity();
    virtual bool SetSeekOffset(float offset);
    virtual float GetSpeedFromModifier(float modifier);                         // 26
    virtual bool IsAvoidanceSteer();
    virtual bool HasQuaternionOrientation();
    virtual void GetOrientation(Toshi::TQuaternion& orientation);
    virtual void SetSpeed(float speed);                                         // 30
    virtual void SetDesiredSpeed(float speed);
    virtual void SetVelocity(const Toshi::TVector3& velocity);
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void SetPositionOffset(const Toshi::TVector3& offset);
    virtual bool DoesSupportSteerInteraction();                                 // 35
    virtual ASteerInteraction* GetCurrentSteerInteraction();
    virtual bool AssignSteerInteraction(ASteerInteraction* interaction);
    virtual bool CancelSteerInteraction();
    virtual unsigned char GetObstructFlags();
    virtual ASteerKinematics* GetSteerKinematics();                             // 40

protected:
    void ValidateLOD(int& lod);

protected:
    virtual bool Imp_Update(float deltaTime);                                   // 41
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3);
    virtual bool Imp_Command_SetAvoidUnit(AUnit& unit, float distance, bool flag);
    virtual bool Imp_Command_MaintainDistance(AUnit& unit, float distance);
    virtual bool Imp_Command_SeekActionPoint(const AUnit& unit, const AActionPoint& actionPoint, bool flag);
    virtual bool Imp_Command_SeekDrive(unsigned char drive);
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3& direction);
    virtual bool Imp_Command_SetPushed(const Toshi::TVector3& direction, float force);
    virtual bool Imp_Command_ConnectToRoadNetwork(ARoadPoint& roadPoint);
    virtual bool Imp_Command_DisconnectFromRoadNetwork();
    virtual bool Imp_Command_SetTargetRoadSegment(ARoadSegment& roadSegment);
    virtual bool Imp_Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type);
    virtual void Imp_Draw();                                                    // 60
    virtual void Imp_ChangedLOD(int lod);
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_ClearTarget();
protected:
    virtual bool Imp_SetPosition(const Toshi::TVector3& position);
protected:
    virtual bool Imp_Create(ASteer& other, int lod);
    virtual bool Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod);
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_StartSteeringEffect();
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_SetLockToGround(bool lock);
    virtual bool Imp_IsInBuilding(const AUnit& building) const;
    virtual AUnitBuilding* Imp_GetCurrentlyInsideBuilding() const;
    virtual bool Imp_IsOnRoadSegment(const ARoadSegment& roadSegment) const;
    virtual void Imp_RoadSegmentInvalidated(const ARoadSegment* roadSegment);
    virtual void Imp_RoadPointInvalidated(const ARoadPoint* roadPoint);
    virtual const ARoadPoint* Imp_GetCurrentRoadPoint() const;
    virtual const ARoadPoint* Imp_GetNextRoadPoint() const;
    virtual const ARoadSegment* Imp_GetCurrentRoadSegment() const;              // 79

protected:
    void SetOwner(AUnit& unit);

protected:
    /* 0x04 */ Toshi::TEmitter<ASteer, SteerEvent> m_oSteerEvent;
    /* 0x10 */ AUnitProxy* m_pUnitProxy;
    /* 0x14 */ float m_fSpeedModifier;

public:
    // declared after the virtual overload so that it does not move that one's vtable slot
    bool SetPosition(const Toshi::TVector3& position);

private:
    static unsigned int ms_uiDebugFlags;
};

#endif
