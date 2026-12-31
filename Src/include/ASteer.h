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

class __declspec(dllexport) ASteerTraits
{
    friend class ACreatureSteer;
public:
    /* 0x04 */ float m_unk04;
    /* 0x08 */ float m_unk08;
    /* 0x0C */ float m_unk0C;
    /* 0x10 */ float m_unk10;
    /* 0x14 */ float m_unk14;
    /* 0x18 */ float m_fArrivalDistance;          // name: caller (AHelicopterSteer passes it to AttachArrival)
    /* 0x1C */ float m_unk1C;
    /* 0x20 */ float m_unk20;
    /* 0x24 */ float m_unk24;
    /* 0x28 */ float m_unk28;

public:
    ASteerTraits();
    ASteerTraits& operator=(const ASteerTraits& other)
    {
        Toshi::TSystem::MemCopy(this, &other, sizeof(*this));
        return *this;
    }
    virtual ~ASteerTraits();

private:
    void Init();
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
    ASteerKinematics();
};

class ASteer : public Toshi::TObject
{
    friend class AUnitHelicopter;
    friend class ARoadAddonInteraction;
    friend class AMission;
    friend class AActiveUnit;
    friend class ARoadSegment;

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
    __declspec(dllexport) float GetSpeedModifier() const { return m_fSpeedModifier; }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool SetSpeedModifier(float modifier)
    {
        if (modifier < 0.0f)
        {
            return false;
        }
        m_fSpeedModifier = modifier;
        return true;
    }
    Toshi::TEmitter<ASteer, SteerEvent>& GetSteerEvent();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AUnit& GetParentUnit() const
    {
        return *m_pUnitProxy.Get()->m_pUnit;
    }
    const ARoadPoint* GetNextRoadPoint() const;
    __declspec(dllexport) const ARoadSegment* GetCurrentRoadSegment() const
    {
        return Imp_GetCurrentRoadSegment();
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const ARoadPoint* GetCurrentRoadPoint() const
    {
        return Imp_GetCurrentRoadPoint();
    }
    __declspec(dllexport) void RoadPointInvalidated(const ARoadPoint* roadPoint)
    {
        Imp_RoadPointInvalidated(roadPoint);
    }
    void RoadSegmentInvalidated(const ARoadSegment* roadSegment);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsOnRoadSegment(const ARoadSegment& roadSegment) const
    {
        return Imp_IsOnRoadSegment(roadSegment);
    }
    __declspec(dllexport) AUnitBuilding* GetCurrentlyInsideBuilding() const
    {
        return Imp_GetCurrentlyInsideBuilding();
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetLOD(int currentLOD, int newLOD)
    {
        int maxLOD = Imp_GetMaxLOD();
        if (currentLOD > maxLOD)
        {
            currentLOD = maxLOD;
        }
        if (newLOD > maxLOD)
        {
            newLOD = maxLOD;
        }
        if (newLOD != currentLOD)
        {
            Imp_ChangedLOD(newLOD);
        }
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsInBuilding(const AUnit& building) const
    {
        return Imp_IsInBuilding(building);
    }
    void SetLockToGround(bool lock);
    __declspec(dllexport) void StopSteeringEffect()
    {
        Imp_StopSteeringEffect();
    }
    __declspec(dllexport) void StartSteeringEffect()
    {
        Imp_StartSteeringEffect();
    }
    __declspec(dllexport) void SetFacing(const Toshi::TVector3& facing)
    {
        Imp_SetFacing(facing);
    }
    float GetCollisionRadius();
    void Draw();
    __declspec(dllexport) void ClearTarget()
    {
        Imp_ClearTarget();
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool Command_SetTargetBuilding(AUnitBuilding& building, AInteriorNetworkNames::NetworkTypes type)
    {
        return Imp_Command_SetTargetBuilding(building, type);
    }
    __declspec(dllexport) bool Command_SetTargetRoadSegment(ARoadSegment& roadSegment)
    {
        return Imp_Command_SetTargetRoadSegment(roadSegment);
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool Command_DisconnectFromRoadNetwork()
    {
        return Imp_Command_DisconnectFromRoadNetwork();
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool Command_ConnectToRoadNetwork(ARoadPoint& roadPoint)
    {
        return Imp_Command_ConnectToRoadNetwork(roadPoint);
    }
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
    __declspec(dllexport) bool Update(float deltaTime)
    {
        return Imp_Update(deltaTime);
    }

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
    void SerialiseKinematics(ASaveData& data);
    ASteerKinematics* DeserialiseKinematics(ASaveData& data, const Toshi::TClass* kinematicsClass);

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
    virtual bool Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod);
    virtual bool Imp_Create(ASteer& other, int lod);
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
    /* 0x10 */ Toshi::TManagedPtr<AUnitProxy> m_pUnitProxy;
    /* 0x14 */ float m_fSpeedModifier;

public:
    // declared after the virtual overload so that it does not move that one's vtable slot
    __declspec(dllexport) bool SetPosition(const Toshi::TVector3& position)
    {
        return Imp_SetPosition(position);
    }

private:
    static unsigned int ms_uiDebugFlags;

public:
    __declspec(dllexport) bool Create(const Toshi::TVector3& position, AUnit& unit, int lod)
    {
        ValidateLOD(lod);
        m_pUnitProxy = unit.m_oProxy;
        return Imp_Create(*unit.GetUnitSteerTraits(), position, lod);
    }
    bool Create(ASteer &, int);

protected:
    Toshi::TVector2 GetRelativeToVehicle2D(const Toshi::TVector2&);

public:
    ASteer(const ASteer& other);
};

#endif
