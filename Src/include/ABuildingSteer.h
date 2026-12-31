// ABuildingSteer (SimJP.exe): steering of a unit while it is inside a building.
#ifndef ABUILDINGSTEER_H
#define ABUILDINGSTEER_H
#include "ASteer.h"
#include "AUnitBuilding.h"
#include "AInteriorPath.h"

class ABuildingSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ABuildingSteer)

public:
    AInteriorNetworkNames::NetworkTypes GetNetworkType();

public:
    ABuildingSteer();
    virtual ~ABuildingSteer();
    virtual bool Serialise(ASaveData& data, AUnit& unit, int lod);
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int lod);

public:
    virtual ASteerKinematics* GetSteerKinematics();
    virtual bool DoesSupportSteerInteraction();
    virtual ASteerInteraction* GetCurrentSteerInteraction();

public:
    AUnitBuilding& GetBuilding() const;
public:
    const ARoadPoint* GetExitRoadPoint() const;
public:

protected:
    virtual AUnitBuilding* Imp_GetCurrentlyInsideBuilding() const;
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual float Imp_GetCollisionRadius();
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
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*);
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual const ARoadPoint* Imp_GetCurrentRoadPoint() const;
    virtual bool Imp_IsInBuilding(const AUnit& building) const;
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_SetPosition(const Toshi::TVector3&);
    virtual void Imp_ClearTarget();
    virtual void Imp_ChangedLOD(int);
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Create(ASteer&, int);

private:
    const Toshi::TClass* GetKinematicsClassForLod(int lod);
    void ProcessWander(float);

private:
    virtual bool Imp_Create(const ASteerTraits&, const Toshi::TVector3&, int);

private:
    /* 0x18 */ ASteerKinematics* m_pKinematics;
    /* 0x1C */ AUnitBuilding* m_pBuilding;
    /* 0x20 */ ARoadPoint* m_pExitRoadPoint;
    /* 0x24 */ AInteriorPath::AUserData m_oUserData;
    /* 0x38 */ int m_iState;
    /* 0x3C */ Toshi::TVector3 m_oStartPosition;        // names: caller (GetPathStartPosition)
    /* 0x48 */ Toshi::TVector3 m_oStartDirection;
    /* 0x54 */ Toshi::TManagedPtr<ASteerInteraction> m_pSteerInteraction;

    static int ms_iMaxLOD;
    static const Toshi::TClass& scm_rKinematicsLOD_0;
    static const Toshi::TClass& scm_rKinematicsLOD_1;
public:
    virtual void PostDeserialiseLink();

public:
    virtual bool AssignSteerInteraction(ASteerInteraction *);

public:
    virtual bool CancelSteerInteraction();

protected:
    virtual bool Imp_Update(float);

public:
    bool Create(AUnit &, int, AUnitBuilding &, ABuildingExit &, AInteriorLink &);
};

#endif
