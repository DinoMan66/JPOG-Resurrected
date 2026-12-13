// ACreatureSteer (SimJP.exe): ground steering of dinosaurs.
#ifndef ACREATURESTEER_H
#define ACREATURESTEER_H
#include "TNodeList.h"
#include "ASteer.h"

class APathElement : public Toshi::TNodeList<APathElement>::TNode
{
};

class ACreatureSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ACreatureSteer)

public:
    ACreatureSteer();
    static void __stdcall ToggleSteerLOG();

public:
    float GetNHRMin() const;
    void SetNHRMin(float value);
    float GetTurnSpeedDampener() const;
    void SetTurnSpeedDampener(float value);
    float GetFieldWeight() const;
    void SetFieldWeight(float value);
    float GetPlanStaightening() const;
    void SetPlanStaightening(float value);
    float GetPathStraightening() const;
    void SetPathStraightening(float value);
    void SetSteerProcessing(bool enable);
    __declspec(dllexport) void SetNoAvoidanceWorld(bool enable)
    {
        if (enable)
        {
            m_uiSteerFlags |= 0x4000;
        }
        else
        {
            m_uiSteerFlags &= ~0x4000;
        }
    }
    __declspec(dllexport) void SetNoAvoidanceSteer(bool enable)
    {
        if (enable)
        {
            m_uiSteerFlags |= 0x2000;
        }
        else
        {
            m_uiSteerFlags &= ~0x2000;
        }
    }
    unsigned int GetLevel() const;
    void SetLevel(unsigned int level);
    float GetRadius();
    void ClearSteerStuck();
    bool GetSteerStuck() const;
    void SetAngularSpeed(float);
    bool CollisionOccured(AUnit&, Toshi::TVector3&, bool&);
    Toshi::TVector3& GetTargetPosition();
    float GetMaxSpeed();

public:
    virtual unsigned char GetObstructFlags();
    virtual const ASteerTraits& GetTraits();
    virtual void SetSpeed(float speed);
    virtual Toshi::TVector3 GetMovementDir();
    virtual Toshi::TVector3 GetVelocity();
    virtual Toshi::TVector3 GetFacingDir();
    virtual Toshi::TVector3 GetPosition();
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void SetPosition(Toshi::TVector3& position);
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual void GetPosition(Toshi::TVector3& position);
    virtual void ValidatePosition(const Toshi::TVector3&, const Toshi::TVector3&);
    virtual void SetVehicleType(ASteerType type);
    virtual ASteerType GetVehicleType();
    virtual void SetDesiredSpeed(float speed);
    virtual float GetSpeedFromModifier(float modifier);
    virtual void GetMovementDir(Toshi::TVector3& direction);
    virtual float GetAngularVelocity();
    virtual float GetSpeed();
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);
    virtual void PostDeserialiseLink();

protected:
    virtual bool IsAvoidanceSteer();
    virtual void ResetCommandFlags();
    virtual void Imp_SetLockToGround(bool lock);
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual void Imp_SetFacing(const Toshi::TVector3& direction);
    virtual void Imp_ClearTarget();
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_Draw();
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_ChangedLOD(int);
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Command_SeekDrive(unsigned char);
    virtual bool Imp_Command_MaintainDistance(AUnit&, float);
    virtual bool Imp_Command_SeekRandomly();

private:
    void SetFlagsConditionally(unsigned int flags, bool set);
    bool IsFlags(unsigned int flags) const;
    void ClearFlags(unsigned int flags);
    void SetFlags(unsigned int flags);

private:
    /* 0x18 */ unsigned char m_unk18[0xC];
    /* 0x24 */ ASteerType m_eVehicleType;
    /* 0x28 */ float m_fPathStraightening;
    /* 0x2C */ float m_fPlanStraightening;
    /* 0x30 */ float m_fFieldWeight;
    /* 0x34 */ float m_fTurnSpeedDampener;
    /* 0x38 */ float m_fNHRMin;
    /* 0x3C */ unsigned char m_unk3C[4];
    /* 0x40 */ Toshi::TNodeList<APathElement> m_oPath;
    /* 0x50 */ unsigned int m_uiLevel;
    /* 0x54 */ unsigned char m_unk54[4];
    /* 0x58 */ Toshi::TVector3 m_oPreviousPosition;
    /* 0x64 */ Toshi::TVector3 m_oPosition;
    /* 0x70 */ Toshi::TVector2 m_oFacing;
    /* 0x78 */ Toshi::TVector2 m_oDesiredFacing;
    /* 0x80 */ float m_fSpeed;
    /* 0x84 */ float m_fAngularVelocity;
    /* 0x88 */ float m_fDesiredSpeed;
    /* 0x8C */ unsigned char m_unk8C[0x10];
    /* 0x9C */ ASteerTraits* m_pTraits;
    /* 0xA0 */ unsigned char m_unkA0[0x10];
    /* 0xB0 */ Toshi::TVector3 m_oTargetPosition;
    /* 0xBC */ unsigned char m_unkBC[0xC];
    /* 0xC8 */ unsigned int m_uiSteerFlags;
    /* 0xCC */ int m_iSteerState;
    /* 0xD0 */ unsigned char m_unkD0[4];
    /* 0xD4 */ unsigned char m_ucObstructFlags;
    /* 0xD5 */ unsigned char m_unkD5[0xB];

public:
    void DiscardCurrentPath();
};

#endif
