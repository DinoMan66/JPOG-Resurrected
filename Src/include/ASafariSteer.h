// ASafariSteer (SimJP.exe): steering of the safari jeep. Member names follow the accessors.
#ifndef ASAFARISTEER_H
#define ASAFARISTEER_H
#include "ACollider2D.h"
#include "ASteer.h"
#include "AUnitManager.h"

class ASafariNetwork;
class ASafariPoint;

class ASafariSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ASafariSteer)

public:
    enum JeepFlags { };

    ASafariSteer();
    virtual ~ASafariSteer();
    void AssignSafariNetwork(ASafariNetwork* network);

    __declspec(dllexport) const float& GetRPMs()
    {
        return m_fRPMs;
    }
    __declspec(dllexport) const float& GetCurrentTraction()
    {
        return m_fTraction;
    }
    __declspec(dllexport) bool IsAvoidState(const int& state)
    {
        return m_iAvoidState == state;
    }
    // Defined ahead of IsSteerState: the original calls IsSteerState out of line from here (EDG inlines
    // only in-class functions defined earlier in the class, as far as we can tell) but inlines it elsewhere.
    __declspec(dllexport) bool IsAtRestPoint()
    {
        return IsSteerState(3);
    }
    __declspec(dllexport) bool IsSteerState(const int& state) { return m_iSteerState == state; }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void ResetFuel()
    {
        m_fFuel = m_fMaxFuel;
        m_uiFlags &= ~0x200;
    }
    __declspec(dllexport) float GetNormalisedFuelLeft()
    {
        if (m_fFuel > 0.0f)
        {
            return m_fFuel / m_fMaxFuel;
        }
        return 0.0f;
    }
    __declspec(dllexport) bool HasFuelLeft()
    {
        if (m_fFuel > 0.0f)
        {
            return true;
        }
        return false;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void WantsUserControl(bool wants)
    {
        if (wants == true)
        {
            m_uiFlags |= 0x8;
        }
        else
        {
            m_uiFlags &= ~0x8;
        }
    }
    __declspec(dllexport) void SetFleeState()
    {
        m_uiFlags |= 0x4;
    }
    __declspec(dllexport) bool IsFlagSet(JeepFlags flag)
    {
        return (m_uiFlags & flag) != 0;
    }
    __declspec(dllexport) void RemoveFlag(JeepFlags flag)
    {
        m_uiFlags &= ~flag;
    }
    __declspec(dllexport) void SetFlag(JeepFlags flag)
    {
        m_uiFlags |= flag;
    }
    __declspec(dllexport) void StopSteeringEffect()
    {
        StopSteer();
    }
    __declspec(dllexport) bool IsRideComplete() { return m_bRideComplete; }
    void SetUserControlled(bool controlled);
    float GetNormalisedRPMs();
    void SetRestPoint(Toshi::TVector3& position);
    void StopSteer();
    void StartSteer();
    bool IsHeadingForEndPoint();
    bool IsHeadingForStartPoint();
    void ThrowEvent_JeepDestroyed();
    virtual ASteerType GetVehicleType();
    virtual void SetDesiredSpeed(float);
    virtual float GetSpeedFromModifier(float);
    virtual bool SetSeekOffset(float);
    virtual float GetAngularVelocity();
    virtual float GetSpeedRatio();
    virtual void SetSpeed(float);
    virtual float GetSpeed();
    virtual void SetPosition(Toshi::TVector3& position);
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetMovementDir();
    virtual void GetMovementDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetFacingDir();
    virtual const ASteerTraits& GetTraits();
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void GetPosition(Toshi::TVector3& position);
    virtual Toshi::TVector3 GetVelocity();                          // slot 18
    virtual void GetVelocity(Toshi::TVector3& velocity);            // slot 17
    virtual Toshi::TVector3 GetPosition();

private:
    bool IsAreaObstructed(Toshi::TVector3& position);
public:
    static bool __stdcall IsMountain(const unsigned int& x, const unsigned int& z, float& height);
    static bool __stdcall IsDeepWater(const unsigned int& x, const unsigned int& z, float& height);
    static const float __stdcall ImpassableWaterDepth();
    static const float __stdcall ImpassableMountainHeight();

protected:
    virtual void Imp_RoadPointInvalidated(const ARoadPoint*);
    virtual void Imp_RoadSegmentInvalidated(const ARoadSegment*);
    virtual bool Imp_IsOnRoadSegment(const ARoadSegment&) const;
    virtual void Imp_SetLockToGround(bool);
    virtual int Imp_GetMaxLOD() const;
    virtual void Imp_ClearTarget();
    virtual void Imp_ChangedLOD(int);
    virtual bool Imp_Command_SetPushed(const Toshi::TVector3&, float);
    virtual bool Imp_Command_FaceDirection(const Toshi::TVector3&);
    virtual bool Imp_Command_SeekDrive(unsigned char);
    virtual bool Imp_Command_SeekActionPoint(const AUnit&, const AActionPoint&, bool);
    virtual bool Imp_Command_MaintainDistance(AUnit&, float);
    virtual bool Imp_Command_SetTargetUnit(AUnit&, bool, bool, bool);
    virtual bool Imp_Command_None();
    virtual bool Imp_Command_SeekRandomly();
    virtual bool Imp_Command_WanderLines();
    virtual bool Imp_Command_WanderPathfindingSpecific();
    virtual bool Imp_HasArrived() const;
    virtual void Imp_StopSteeringEffect();
    virtual void Imp_StartSteeringEffect();
    virtual bool Imp_IsInBuilding(const AUnit&) const;
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_Create(ASteer& other, int lod);
    virtual bool Imp_Create(const ASteerTraits& traits, const Toshi::TVector3& position, int lod);
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_Draw();
    virtual bool Imp_Command_SetAvoidUnit(AUnit&, float, bool);
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3*);

private:

    __declspec(dllexport) const Toshi::TVector3& GetRestPoint()
    {
        return m_oRestPoint;
    }
    __declspec(dllexport) void SetAvoidState(const int& state)
    {
        m_iAvoidState = state;
    }
    __declspec(dllexport) void SetSteerState(const int& state)
    {
        m_iSteerState = state;
    }
    Toshi::TVector3 CalculateVehicleMomentum(const float&);
    void DetermineGearSpeeds(const float&);
    void UpdateRPM();
    void ClipToTerrain(Toshi::TVector3&);
    float MaxTurnRate();
    void StopAndWait();
    void CreateGarageColliders();

    static float sm_fStopAndWaitTime;
    static float sm_fMinimumHornWaitTime;
    static float sm_fMinimumHornWaitTimeTolerance;

    /* 0x18 */ Toshi::TVector3 m_oPosition;
    /* 0x24 */ Toshi::TVector3 m_oFacing;
    /* 0x30 */ float m_fCGrad;                   // name: string "C_Grad"
    /* 0x34 */ float m_fTraction;
    /* 0x38 */ float m_fRPMs;
    /* 0x3C */ unsigned char m_unk3C[20];
    /* 0x50 */ float m_fGarageDoorWaitTime;      // name: string "m_fGarageDoorWaitTime"
    /* 0x54 */ float m_fUnk54;
    /* 0x58 */ Toshi::TVector2 m_vSourceWaypoint; // name: string "m_vSourceWaypoint"
    /* 0x60 */ Toshi::TVector2 m_vDestWaypoint;  // name: string "m_vDestWaypoint"
    /* 0x68 */ Toshi::TVector3 m_vSteeringFacing; // name: string "m_vSteeringFacing"
    /* 0x74 */ Toshi::TVector3 m_oUnk74;
    /* 0x80 */ Toshi::TVector3 m_oDFacing;       // name: string "D_Facing"
    /* 0x8C */ Toshi::TVector3 m_oDesiredPosition;
    /* 0x98 */ float m_fAngularVelocity;
    /* 0x9C */ float m_fLastAngSpeed;            // name: string "LastAngSpeed"
    /* 0xA0 */ float m_fSpeed;
    /* 0xA4 */ float m_fMaxTurnRate;
    /* 0xA8 */ ASteerTraits* m_pTraits;
    /* 0xAC */ bool m_bSteeringEffect;
    /* 0xAD */ bool m_bAtDesiredPosition;
    /* 0xAE */ unsigned char m_unkAE[0x2];
    /* 0xB0 */ ASafariNetwork* m_pNetwork;
    /* 0xB4 */ ASafariPoint* m_pCurrentPoint; // name: guess (the network's point at m_iPointIndex)
    /* 0xB8 */ ASafariPoint* m_pPreviousPoint; // name: guess (the point before it)
    /* 0xBC */ bool m_bRideComplete;
    /* 0xC0 */ Toshi::TVector3 m_oRestPoint;
    /* 0xCC */ int m_iSteerState;
    /* 0xD0 */ int m_iAvoidState;
    /* 0xD4 */ int m_iPreviousSteerState;
    /* 0xD8 */ unsigned int m_uiFlags;
    /* 0xDC */ int m_iPointIndex; // name: guess
    /* 0xE0 */ float m_fFuel;
    /* 0xE4 */ float m_fMaxFuel;
    /* 0xE8 */ unsigned char m_unkE8;
    /* 0xE9 */ unsigned char m_unkE9;
    /* 0xEA */ unsigned char m_unkEA[0x2];
    /* 0xEC */ float m_unkEC;
    /* 0xF0 */ Toshi::TVector2 m_oUnkF0;
    /* 0xF8 */ int m_unkF8;
    /* 0xFC */ int m_unkFC;
    /* 0x100 */ unsigned char m_unk100;
    /* 0x101 */ bool m_bDepotDoorOpen;           // name: string "m_bDepotDoorOpen"
    /* 0x104 */ ACollider2D m_oUnk104;
    /* 0x148 */ ACollider2D m_aUnk148[7];
    /* 0x324 */ int m_unk324;
    /* 0x328 */ float m_unk328;
    /* 0x32C */ float m_unk32C;
    /* 0x330 */ unsigned char m_unk330;
    /* 0x331 */ unsigned char m_unk331;
    /* 0x332 */ unsigned char m_unk332[0x2];
    /* 0x334 */ float m_unk334;
    /* 0x338 */ Toshi::TNodeList<AUnitProxyNode> m_oUnk338;
    /* 0x348 */ Toshi::TNodeList<AUnitProxyNode> m_oUnk348;

    static float ms_fImpassableWaterDepth;
    static float ms_fImpassableMountainHeight;
public:
    virtual bool Serialise(ASaveData &, AUnit &, int);

public:
    virtual bool Deserialise(ASaveData &, AUnit &, int);

public:
    virtual void Command_Rotate(float);

public:
    virtual void Command_Translate(Toshi::TVector2 const &);

protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_SetPosition(Toshi::TVector3 const &);

    // virtual functions in the original vtable order
public:
    virtual Toshi::TVector3 GetDesiredPosition();
    virtual bool SeekConstant();
    virtual void SetDesiredPosition(Toshi::TVector3& position);
    virtual bool Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    virtual bool Command_SetUserControl(bool userControl);

private:
    void AvoidUnits();
    void ApplyVelocity(float);
    void ApplyDirection(float);
    void AdjustDirection(float, float);
    void LoadUnitSpecificData();

private:
    void OnReturnToDepot();
    void DoBuildingCollisionVoiceOver();
    void DoDinoCollisionVoiceOver();
    void DoVisitorCollisionVoiceOver();
    float DistanceToTarget(Toshi::TVector3 &);

public:
    void ReloadUnitSpecificData();

private:
    void ManualSteer(float deltaTime);

public:
    void PrepareRide();

private:
    void IncreaseVelocity(float targetSpeed, float deltaTime);
};

#endif
