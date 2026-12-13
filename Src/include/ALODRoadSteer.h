// ALODRoadSteer (SimJP.exe): reduced-detail steering that follows the road network.
#ifndef ALODROADSTEER_H
#define ALODROADSTEER_H
#include "ASteer.h"

#include "ARoadSegment.h"

class ALODRoadSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ALODRoadSteer)

public:
    ALODRoadSteer();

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
    void f634cd0(const ARoadPoint* roadPoint);

    /* 0x18 */ const ARoadSegment* m_pRoadSegment;
    /* 0x1C */ const ARoadPoint* m_pRoadPoint;
    /* 0x20 */ ASteerKinematics* m_pKinematics;
    /* 0x24 */ unsigned char m_unk24[4];
    /* 0x28 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetUnit;
    /* 0x2C */ unsigned char m_ucFlags;
    /* 0x30 */ ASteerInteraction* m_pSteerInteraction;

    static int ms_iMaxLOD;
    static const Toshi::TClass* ms_pNearKinematicsClass;
    static const Toshi::TClass* ms_pFarKinematicsClass;

public:
    virtual ASteerKinematics* GetSteerKinematics();
};

#endif
