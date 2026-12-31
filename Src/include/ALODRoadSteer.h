// ALODRoadSteer (SimJP.exe): reduced-detail steering that follows the road network.
#ifndef ALODROADSTEER_H
#define ALODROADSTEER_H
#include "ASteer.h"

#include "ARoadSegment.h"

class ARoadPath;

class ALODRoadSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ALODRoadSteer)

public:
    ALODRoadSteer();
    virtual ~ALODRoadSteer();

public:
    virtual AUnit* GetTargetedUnit() const;
    virtual ASteerInteraction* GetCurrentSteerInteraction();
    virtual bool DoesSupportSteerInteraction();
    virtual void PostDeserialiseLink();

protected:
    virtual bool Imp_HasArrived() const;
    virtual const ARoadPoint* Imp_GetNextRoadPoint() const;
    virtual const ARoadSegment* Imp_GetCurrentRoadSegment() const;
    virtual const ARoadPoint* Imp_GetCurrentRoadPoint() const;
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_Command_ConnectToRoadNetwork(ARoadPoint& roadPoint);
    virtual int Imp_GetMaxLOD() const;
    virtual bool Imp_IsOnRoadSegment(const ARoadSegment& roadSegment) const;
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_Draw();
    virtual bool Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool);
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3&);
    virtual bool Imp_Command_SeekDrive(unsigned char);
    virtual bool Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool);
    virtual bool Imp_Command_MaintainDistance(AUnit&, float);
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*);

protected:
    const Toshi::TClass* GetKinematicsClassForLod(int lod);

private:
    void DecrementSegmentPopulation(ARoadSegment* segment);
    void IncrementSegmentPopulation(ARoadSegment* segment);

private:

    /* 0x18 */ ARoadSegment* m_pRoadSegment;
    /* 0x1C */ const ARoadPoint* m_pRoadPoint;
    /* 0x20 */ ASteerKinematics* m_pKinematics;
    /* 0x24 */ ARoadPath* m_pRoadPath;                      // name: caller (ProcessFollowPathNext)
    /* 0x28 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetUnit;
    bool HasArrivedFlag() const { return (m_ucFlags & 0x1) != 0; }              // name: guess
    bool IsFreeOfInteraction() const { return m_pSteerInteraction == 0; }       // name: guess

    /* 0x2C */ unsigned char m_ucFlags;
    /* 0x30 */ Toshi::TManagedPtr<ASteerInteraction> m_pSteerInteraction;

    static int ms_iMaxLOD;
    static const Toshi::TClass& scm_rKinematicsLOD_0;
    static const Toshi::TClass& scm_rKinematicsLOD_1;

public:
    virtual ASteerKinematics* GetSteerKinematics();
public:
    virtual bool Serialise(ASaveData &, AUnit &, int);

public:
    virtual bool Deserialise(ASaveData &, AUnit &, int);

public:
    virtual bool AssignSteerInteraction(ASteerInteraction *);

public:
    virtual bool CancelSteerInteraction();

protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_Command_WanderPathfindingSpecific();

protected:
    virtual bool Imp_Command_SetAvoidUnit(AUnit &, float, bool);

protected:
    virtual bool Imp_Command_DisconnectFromRoadNetwork();

protected:
    virtual bool Imp_Command_SetTargetRoadSegment(ARoadSegment &);

protected:
    virtual bool Imp_Command_SetTargetBuilding(AUnitBuilding &, AInteriorNetworkNames::NetworkTypes);

protected:
    virtual void Imp_ChangedLOD(int);

protected:
    virtual void Imp_ClearTarget();

protected:
    virtual bool Imp_SetPosition(Toshi::TVector3 const &);

protected:
    virtual bool Imp_Create(ASteer &, int);

protected:
    virtual bool Imp_Create(ASteerTraits const &, Toshi::TVector3 const &, int);

protected:
    virtual void Imp_RoadSegmentInvalidated(ARoadSegment const *);

protected:
    virtual void Imp_RoadPointInvalidated(ARoadPoint const *);

private:
    void SeekRoadPoint(ARoadPoint const &);

private:
    void Arrive();
    void PathBroken(bool);

private:
    void ProcessWanderNext();
    bool ProcessFollowPathNext(bool);
    static bool __stdcall IsDecisionPoint(ARoadPoint const &);
};

#endif
