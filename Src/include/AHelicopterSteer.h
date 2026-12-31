// AHelicopterSteer (SimJP.exe): steering and flight states of a helicopter.
#ifndef AHELICOPTERSTEER_H
#define AHELICOPTERSTEER_H
#include "AAirSteer.h"

class AHelicopterSteer : public AAirSteer
{
    friend class AMiniBalloonState;

public:
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);

    TOSHI_DECLARE_CLASS(AHelicopterSteer)

public:
    AHelicopterSteer();
    virtual ~AHelicopterSteer();

public:
    virtual void SetPosition(Toshi::TVector3& position);

public:
    enum State { };
    enum CommandMode { };
    void GetAestheticData(float& a, float& b, float& c, float& d) const;

    virtual void Command_Elevate(float amount);
    virtual void Command_Rotate(float amount);
    float GetFlyingHeight(const Toshi::TVector3& point) const;
    void Command_FlyTo(const Toshi::TVector3& point, float height, float speed);
    void Command_FlyTo(AUnit& unit, float height, float speed);
    void Command_FlyToStrafe(AUnit& unit, float a, float b, float c, float d);

private:

protected:
    static const float m_cfFlightBandHeight;
    static const float m_cfMaxFlightHeight;
    float GetDistToWaypoint2d() const;
    float GetTerrainHeightAt(const Toshi::TVector3& point) const;

public:
public:
    __declspec(dllexport) const State& GetSteerState()
    {
        return m_eState;
    }
public:
    virtual bool IsAvoidanceSteer();
    __declspec(dllexport) float GetSwayModifier() const
    {
        return m_fSwayModifier;
    }
    virtual AUnit* GetTargetedUnit() const;
    __declspec(dllexport) void Command_RotateWorld(float amount)
    {
        Command_Rotate(amount);
    }
    __declspec(dllexport) void Command_ElevateWorld(float amount)
    {
        Command_Elevate(amount);
    }
    bool IsTakingOff() const;
    bool IsLanding() const;
    bool IsFlying() const;
    void Command_Hover();
    void Command_Land(const AUnitBuilding& building);
    void Command_FlyTo(AUnit& unit, float height);
    void Command_FlyTo(const Toshi::TVector3& point, float height);
    void Command_SetUserControl();
    void ResetOrientationAesthetics();
    AUnit* TargettedUnit() const;
protected:
    virtual float GetRadius() const;
    virtual float GetMaxHeight() const;
    virtual float GetMinHeight() const;
    void SetAvoidCollisions(bool avoid);
    void SetState_PreTakeoff();
    bool OverWaypoint() const;
    float GetHeightFromCoord(const Toshi::TVector3& point) const;
    virtual bool Imp_HasArrived() const;
    virtual bool Imp_Command_SetTargetUnit(AUnit& unit, bool flag1, bool flag2, bool flag3);
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    void Command_Land(const Toshi::TVector3& point);
    void Command_Land(const Toshi::TVector3& point, const Toshi::TVector3& direction);
    void SetCommandMode(CommandMode mode);
    void InitTargetData();
    void InitTargetData(const AUnitBuilding& building);
    void InitTargetData(const AUnit& unit, float height);
    void InitTargetData(const Toshi::TVector3& point, float height);
    void UpdateWaypoint(bool force, float time);
    void SetNextState();
    void SetState_Landed();
    void SetState_UserControl();

    /* 0x264 */ CommandMode m_eCommandMode;
    /* 0x268 */ State m_eState;
    /* 0x26C */ Toshi::TVector2 m_oOrientation;  // name: string "Orientation"
    /* 0x274 */ bool m_bArrived;
    /* 0x275 */ unsigned char m_unk275[3];
    /* 0x278 */ float m_fFlightHeight;           // name: string "FlightHeight"
    /* 0x27C */ int m_eTargetType;
    /* 0x280 */ Toshi::TVector3 m_oCurrWaypoint;    // name: string "CurrWaypoint"
    /* 0x28C */ Toshi::TVector3 m_oCurrWaypointDir; // name: string "CurrWaypointDir"
    /* 0x298 */ bool m_bCurrWaypointDirValid;    // name: string "CurrWaypointDirValid"
    /* 0x299 */ unsigned char m_unk299[0x3];
    /* 0x29C */ Toshi::TVector3 m_oTargetPos;    // name: string "TargetPos"
    /* 0x2A8 */ Toshi::TVector3 m_oTargetDir;    // name: string "TargetDir"
    /* 0x2B4 */ bool m_bTargetDirValid;          // name: string "TargetDirValid"
    /* 0x2B5 */ unsigned char m_unk2B5[0x3];
    /* 0x2B8 */ Toshi::TManagedPtr<AUnitProxy> m_pTargetProxy;
    /* 0x2BC */ bool m_bTargetAngleValid;        // name: string "TargetAngleValid"
    /* 0x2BD */ unsigned char m_unk2BD[0x3];
    /* 0x2C0 */ float m_fTargetAngle;            // name: string "TargetAngle"
    /* 0x2C4 */ float m_fTargetDist;             // name: string "TargetDist"
    /* 0x2C8 */ float m_unk2C8;
    /* 0x2CC */ float m_fStrafeAngle;            // name: string "StrafeAngle"
    /* 0x2D0 */ float m_fTargetMaxStrafeDist;    // name: string "TargetMaxStrafeDist"
    /* 0x2D4 */ float m_fTargetMinStrafeDist;    // name: string "TargetMinStrafeDist"
    /* 0x2D8 */ float m_fElevateControl;         // name: string "ElevateControl"
    /* 0x2DC */ float m_fRotateControl;          // name: string "RotateControl"
    /* 0x2E0 */ Toshi::TVector2 m_oTranslateControl; // name: string "TranslateControl"
    /* 0x2E8 */ float m_fAestheticYaw;           // name: string "AestheticYaw"
    /* 0x2EC */ float m_fRollAesthetic;
    /* 0x2F0 */ float m_fPitchAesthetic;
    /* 0x2F4 */ float m_fAestheticRotorSpeed;    // name: string "AestheticRotorSpeed"
    /* 0x2F8 */ float m_unk2F8;
    /* 0x2FC */ float m_unk2FC;
    /* 0x300 */ float m_fSwayModifier;
    /* 0x304 */ bool m_bAvoidCollisions;
    /* 0x305 */ unsigned char m_unk305[0x3];
    /* 0x308 */ float m_fTimeSinceLastCollision; // name: string "TimeSinceLastCollision"
    /* 0x30C */ Toshi::TVector3 m_oLastCollisionSteerControl; // name: string "LastCollisionSteerControl"
    /* 0x318 */ bool m_bOnGround;
    /* 0x319 */ unsigned char m_unk319[3];
    /* 0x31C */ int m_iLandingHelipad;           // name: string "LandingHelipad"
    /* 0x320 */ bool m_bTakingOff;

protected:

private:
    /* 0x324 */ Toshi::TVector3 m_oLastLandingPad;  // name: string "LastLandingPad"
public:
    virtual void Command_Translate(Toshi::TVector2 const &);

protected:
    virtual bool Imp_Update(float);

protected:
    virtual bool Imp_Create(ASteerTraits const &, Toshi::TVector3 const &, int);

public:
    virtual void StopMovement();

protected:
    virtual void UpdateForces(float);

protected:
    void SetState_Takeoff();
    void SetState_Landing();

protected:
    bool AtFlightHeight() const;
    float AngleBetween(Toshi::TVector2 const &, Toshi::TVector2 const &) const;
    void CalcOffsetTarget(Toshi::TVector3 &) const;
    bool DoState_Flying(float);
    bool DoState_FlyingToTarget_Strafe(float);
    bool DoState_Takeoff(float);
    bool DoState_Landing(float);
    bool DoState_Landed(float);
    bool DoState_PreTakeoff(float);
    bool DoState_UserControl(float);
    void ExecCurrState(float);

protected:
    void SetState_FlyToTarget_Strafe();
    void SetState_FlyToOffsetTarget();
    void SetState_FlyToWaypoint();
    void SetState_FlyToFlightHeight();

public:
    void Command_TranslateWorld(Toshi::TVector2 const &);

protected:
    void UpdateAesthetics(float);

protected:
    void PredictTargetPosition(Toshi::TVector3&, float) const;
};

#endif
