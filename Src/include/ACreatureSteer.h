// ACreatureSteer (SimJP.exe): ground steering of dinosaurs.
#ifndef ACREATURESTEER_H
#define ACREATURESTEER_H
#include "TNodeList.h"
#include "ASteer.h"

class ASteerManager;
class APathElement : public Toshi::TNodeList<APathElement>::TNode
{
public:
    ~APathElement() {}

    /* 0x0C */ unsigned short m_usX;     // name: caller (GetTargetCoordinates)
    /* 0x0E */ unsigned short m_usZ;
    /* 0x10 */ unsigned char m_unk10[8];
    /* 0x18 */ int m_unk18;
};

class ACreatureSteer : public ASteer, public Toshi::TNodeList<ACreatureSteer>::TNode
{
    TOSHI_DECLARE_CLASS(ACreatureSteer)

    friend class AActiveUnit;

public:
    ACreatureSteer();
    virtual ~ACreatureSteer();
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
    virtual void GetVelocity(Toshi::TVector3& velocity);
    virtual Toshi::TVector3 GetFacingDir();
    virtual Toshi::TVector3 GetPosition();
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void SetPosition(Toshi::TVector3& position);
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual void GetPosition(Toshi::TVector3& position);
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
    /* 0x24 */ ASteerType m_eVehicleType;
    /* 0x28 */ float m_fPathStraightening;
    /* 0x2C */ float m_fPlanStraightening;
    /* 0x30 */ float m_fFieldWeight;
    /* 0x34 */ float m_fTurnSpeedDampener;
    /* 0x38 */ float m_fNHRMin;
    /* 0x3C */ float m_fPushTime;                       // name: function (Imp_Command_SetPushed)
    /* 0x40 */ Toshi::TNodeList<APathElement> m_oPath;
    bool BresCheckConnected(int fromX, int fromZ, int toX, int toZ);

    /* 0x50 */ unsigned int m_uiLevel;
    /* 0x54 */ int m_unk54;
    /* 0x58 */ Toshi::TVector3 m_oPreviousPosition;
    /* 0x64 */ Toshi::TVector3 m_oPosition;
    /* 0x70 */ Toshi::TVector2 m_oFacing;
    /* 0x78 */ Toshi::TVector2 m_oDesiredFacing;
    /* 0x80 */ float m_fSpeed;
    /* 0x84 */ float m_fAngularVelocity;
    /* 0x88 */ float m_fDesiredSpeed;
    /* 0x8C */ float m_unk8C;
    /* 0x90 */ float m_unk90;
    /* 0x94 */ float m_unk94;
    /* 0x98 */ float m_unk98;
    /* 0x9C */ ASteerTraits* m_pTraits;
    /* 0xA0 */ Toshi::TVector3 m_unkA0;
    /* 0xAC */ float m_unkAC;
    /* 0xB0 */ Toshi::TVector3 m_oTargetPosition;
    /* 0xBC */ Toshi::TVector3 m_oTargetFacing;      // name: caller (Imp_Command_SetTargetPoint)
    /* 0xC8 */ unsigned int m_uiSteerFlags;
    /* 0xCC */ int m_iSteerState;
    /* 0xD0 */ float m_unkD0;
    /* 0xD4 */ unsigned char m_ucObstructFlags;
    /* 0xD5 */ unsigned char m_unkD5[0x3];
    /* 0xD8 */ Toshi::TManagedPtr<AUnitProxy> m_oTargetUnit;     // name: caller (ProcessSeekUnit)
    /* 0xDC */ const AActionPoint* m_pActionPoint;     // name: caller (Imp_Command_SeekActionPoint)

public:
    void DiscardCurrentPath();
public:
    virtual bool Deserialise(ASaveData &, AUnit &, int);

public:
    virtual float GetSpeedRatio();

protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_Command_SetTargetPoint(Toshi::TVector3 const &, Toshi::TVector3 const *);

protected:
    virtual bool Imp_Command_WanderPathfindingSpecific();

protected:
    virtual bool Imp_Command_WanderLines();

protected:
    virtual bool Imp_Command_SetTargetUnit(AUnit &, bool, bool, bool);

protected:
    virtual bool Imp_Command_SetAvoidUnit(AUnit &, float, bool);

protected:
    virtual bool Imp_Command_SeekActionPoint(AUnit const &, AActionPoint const &, bool);

protected:
    virtual bool Imp_Command_FaceDirection(Toshi::TVector3 const &);

protected:
    virtual bool Imp_Command_SetPushed(Toshi::TVector3 const &, float);

protected:
    virtual bool Imp_SetPosition(Toshi::TVector3 const &);

protected:
    virtual bool Imp_Create(ASteer &, int);

protected:
    virtual bool Imp_Create(ASteerTraits const &, Toshi::TVector3 const &, int);

    // virtual functions in the original vtable order
public:
    virtual void ValidatePosition(const Toshi::TVector3&, const Toshi::TVector3&);
protected:
    virtual void ResetCommandFlags();
    virtual bool SetSeekPoint(Toshi::TVector3 const &, Toshi::TVector3 const *);

private:
    bool ProcessSeekPoint(Toshi::TVector2 &, Toshi::TVector3 &, float);

private:
    bool ProcessSeekUnit(Toshi::TVector3 &, float);
    bool ProcessStationary(Toshi::TVector3 &);
    bool GetTargetCoordinates(unsigned short &, unsigned short &);
    void SetSteerStuck();

public:
    void PredictFuturePosition(float, Toshi::TVector3 &);

public:
    static void __stdcall ClearCreaturePaths(const Toshi::TVector3& position, float radius);

private:
    void GetCommandDir(Toshi::TVector3& direction, float deltaTime);

private:
    void HardAvoidObject(ASteerManager& steerManager, ASteer& steer, float deltaTime);

private:
    bool ProcessPushed(Toshi::TVector3&, float);

private:
    bool ProcessAvoidUnit(Toshi::TVector3&, float);

private:
    bool ProcessFaceDirection(Toshi::TVector3&);

private:
    bool GetFlockImpulses(Toshi::TVector3&);

public:
    void ObjectObstructedPush(unsigned char& obstructed, unsigned char sides, Toshi::TVector2& push);

private:
    void HardAvoidWorldAsSphere(ASteerManager& steerManager, float radius);
    void HardAvoidWorld(ASteerManager& steerManager, float deltaTime);
    void HardAvoidSphereSphere(float, ASteer&, float);

private:
    void HardAvoidSphereCapsule(float, ASteer&, float, float);

private:
    bool IsPathObstructed(ASteerManager& manager, unsigned int startX, unsigned int startZ, unsigned int endX, unsigned int endZ, int& lastX, int& lastZ);
};

#endif
