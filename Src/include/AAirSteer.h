// AAirSteer (SimJP.exe): steering of flying units.
#ifndef AAIRSTEER_H
#define AAIRSTEER_H
#include "ASteer.h"

class AAirSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(AAirSteer)

public:
    struct AAvoidedUnit
    {
        AAvoidedUnit() : m_bUnk04(false), m_unk0C(0)
        {
        }
        AAvoidedUnit& f62d8e0(const class AProxUnit& unit);

        /* 0x00 */ int m_unk00;
        /* 0x04 */ bool m_bUnk04;
        /* 0x08 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
        /* 0x0C */ int m_unk0C;
    };

public:
    AAirSteer();
    virtual ~AAirSteer();

public:
    virtual void SetDesiredSpeed(float);
    virtual float GetSpeedFromModifier(float);
    virtual bool SetSeekOffset(float);
    virtual float GetAngularVelocity();
    virtual float GetSpeedRatio();
    virtual const ASteerTraits& GetTraits();

protected:
    void UpdateVelocity(float deltaTime);

public:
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

protected:
    __declspec(dllexport) bool ArrivalComplete()
    {
        return m_bArrivalComplete;
    }
    __declspec(dllexport) void SetHardCollisions(bool hard)
    {
        m_bHardCollisions = hard;
    }
    float GetMaxSpeed();
    void RemoveArrival();
    void DetachRotationArrival(float time);
    void ApplyForce(const Toshi::TVector3& force);

protected:
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_ChangedLOD(int);
    virtual void Imp_Draw();
    virtual bool Imp_Command_SeekDrive(unsigned char);
    virtual bool Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool);
    virtual bool Imp_Command_MaintainDistance(AUnit&, float);
    virtual bool Imp_Command_SetAvoidUnit(AUnit&, float, bool);
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3&);
    virtual bool Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool);
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3&, const Toshi::TVector3*);
    virtual bool Imp_Update(float);
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_SetPosition(const Toshi::TVector3& position);
    virtual void Imp_ClearTarget();
    virtual bool Imp_Create(ASteer&, int);
    virtual bool Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod);

private:
    /* 0x18 */ Toshi::TVector3 m_oForce;
    /* 0x24 */ Toshi::TVector3 m_oRotationAccum; // name: string "RotationAccum"
    /* 0x30 */ Toshi::TVector3 m_oRotationalVelocity; // name: string "RotationalVelocity"
    /* 0x3C */ Toshi::TVector3 m_oPosition;

protected:
    void ClipCoordsToMap(float& x, float& z) const;
    void AttachRotationArrival(const Toshi::TVector3& direction, float time);

    friend class AHelicopterSteer;
    friend class ABalloonSteer;

private:
    /* 0x48 */ Toshi::TVector3 m_oFacing;
    /* 0x54 */ Toshi::TVector3 m_oVelocity;
    /* 0x60 */ Toshi::TVector3 m_oMovementDir;
    /* 0x6C */ Toshi::TVector2 m_oActualTranslateControl; // name: string "ActualTranslateControl"
    /* 0x74 */ float m_fMaxForceForwards;        // name: string "MaxForceForwards"
    /* 0x78 */ float m_fMaxForceRight;           // name: string "MaxForceRight"
    /* 0x7C */ float m_fMaxForceUp;              // name: string "MaxForceUp"
    /* 0x80 */ float m_fMaxForceDown;            // name: string "MaxForceDown"
    /* 0x84 */ float m_fMaxAccelPosRot;          // name: string "MaxAccelPosRot"
    /* 0x88 */ float m_fMaxAccelNegRot;          // name: string "MaxAccelNegRot"
    /* 0x8C */ float m_fRotationalDamping;   // name: string "RotationalDamping"
    /* 0x90 */ float m_fElevateArrivalUp;        // name: string "ElevateArrivalUp"
    /* 0x94 */ float m_fElevateArrivalDown;      // name: string "ElevateArrivalDown"
    /* 0x98 */ float m_fMaxSpeedUp;   // name: string "MaxSpeedUp"
    /* 0x9C */ float m_fMaxSpeedDown;   // name: string "MaxSpeedDown"
    /* 0xA0 */ float m_fCrossSectionalArea_Side;   // name: string "CrossSectionalArea_Side"
    /* 0xA4 */ float m_fCrossSectionalArea_Front;   // name: string "CrossSectionalArea_Front"
    /* 0xA8 */ float m_fCrossSectionalArea_Top;   // name: string "CrossSectionalArea_Top"
    /* 0xAC */ float m_fDragCoeff_Side;   // name: string "DragCoeff_Side"
    /* 0xB0 */ float m_fDragCoeff_Front;   // name: string "DragCoeff_Front"
    /* 0xB4 */ float m_fDragCoeff_Top;   // name: string "DragCoeff_Top"
    /* 0xB8 */ int m_iNumAvoidedUnits;       // name: caller (UpdateProxUnits)
    /* 0xBC */ AAvoidedUnit m_aAvoidedUnits[20];                 // name: guess (Imp_Command_SetAvoidUnit)
    /* 0x1FC */ ASteerTraits m_oTraits;
    /* 0x228 */ float m_fHashRadius;             // name: string "HashRadius"
    /* 0x22C */ bool m_bHandleArrival;           // name: string "HandleArrival"
    /* 0x22D */ unsigned char m_unk22D[0x3];
    /* 0x230 */ Toshi::TVector3 m_oArrivalTarget; // name: string "ArrivalTarget"
    /* 0x23C */ float m_fArrivalDist;            // name: string "ArrivalDist"
    /* 0x240 */ bool m_bArrivalComplete;
    /* 0x241 */ bool m_bRotationArrival; // name: guess (set by AttachRotationArrival)
    /* 0x242 */ unsigned char m_unk242[0x2];
    /* 0x244 */ Toshi::TVector2 m_oRotationArrivalDir; // name: guess (x and z of the facing to arrive at)
    /* 0x24C */ float m_fRotationArrivalTime; // name: guess
    /* 0x250 */ bool m_bHardCollisions;
    /* 0x251 */ bool m_bUnk251;
    /* 0x252 */ unsigned char m_unk252[0x2];
    /* 0x254 */ float m_unk254;
    /* 0x258 */ const Toshi::TClass* m_pParentClass;      // name: guess (GetCollisionPriority compares the class of the units with it)
    /* 0x25C */ float m_fUnk25C;
    /* 0x260 */ float m_fUnk260;
public:
    virtual bool Serialise(ASaveData &, AUnit &, int);

public:
    virtual bool Deserialise(ASaveData &, AUnit &, int);

protected:

protected:

    // virtual functions in the original vtable order
public:
    virtual bool SeekConstant();
protected:
    Toshi::TVector3 CalcAirResistance(const Toshi::TVector3& velocity, float area, float dragCoefficient);
    virtual void StopMovement();
    virtual bool Imp_SetSpeedModifier(float);
    virtual float GetMinHeight() const = 0;
    virtual float GetMaxHeight() const = 0;
    virtual float GetRadius() const = 0;
    virtual void UpdateForces(float);

protected:
    void ApplyRotation(float, float, float);

protected:
    void AttachArrival(Toshi::TVector3 const &, float);
    Toshi::TVector3 GetRelativeToVehicle(Toshi::TVector3 const &) const;

protected:
    Toshi::TVector3 GetRelativeToWorld(const Toshi::TVector3& offset) const;

protected:
    int GetCollisionPriority(AUnit*);

protected:
    void UpdateProxUnits(float, bool);
};

#endif
