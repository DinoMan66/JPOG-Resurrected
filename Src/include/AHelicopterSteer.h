// AHelicopterSteer (SimJP.exe): steering and flight states of a helicopter.
#ifndef AHELICOPTERSTEER_H
#define AHELICOPTERSTEER_H
#include "AAirSteer.h"

class AHelicopterSteer : public AAirSteer
{
public:
    virtual bool Serialise(ASaveData& data, AUnit& unit, int version);
    virtual bool Deserialise(ASaveData& data, AUnit& unit, int version);

    TOSHI_DECLARE_CLASS(AHelicopterSteer)

public:
    virtual void SetPosition(Toshi::TVector3& position);

public:
    enum State { };

    virtual void Command_Elevate(float amount);
    virtual void Command_Rotate(float amount);
    float GetFlyingHeight(const Toshi::TVector3& point) const;
    void Command_FlyTo(const Toshi::TVector3& point, float height, float speed);
    void Command_FlyTo(AUnit& unit, float height, float speed);
    void Command_FlyToStrafe(AUnit& unit, float a, float b, float c, float d);

private:
    void f631170();
    void f631290(const AUnitBuilding& building);
    void f633860(int state);
    void f6338a0(AUnit& unit, float height);

protected:
    float GetDistToWaypoint2d() const;
    float GetTerrainHeightAt(const Toshi::TVector3& point) const;

public:
public:
    const State& GetSteerState();
public:
    virtual bool IsAvoidanceSteer();
    float GetSwayModifier() const;
    virtual AUnit* GetTargetedUnit() const;
    void Command_RotateWorld(float amount);
    void Command_ElevateWorld(float amount);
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

    /* 0x264 */ unsigned char m_unk264[4];
    /* 0x268 */ State m_eState;
    /* 0x26C */ unsigned char m_unk26C[8];
    /* 0x274 */ bool m_bArrived;
    /* 0x275 */ unsigned char m_unk275[7];
    /* 0x27C */ int m_eTargetType;
    /* 0x280 */ unsigned char m_unk280[0x38];
    /* 0x2B8 */ AUnitProxy* m_pTargetProxy;
    /* 0x2BC */ unsigned char m_unk2BC[0x30];
    /* 0x2EC */ float m_fRollAesthetic;
    /* 0x2F0 */ float m_fPitchAesthetic;
    /* 0x2F4 */ unsigned char m_unk2F4[0xC];
    /* 0x300 */ float m_fSwayModifier;
    /* 0x304 */ bool m_bAvoidCollisions;
    /* 0x305 */ unsigned char m_unk305[0x13];
    /* 0x318 */ bool m_bOnGround;
    /* 0x319 */ unsigned char m_unk319[7];
    /* 0x320 */ bool m_bTakingOff;

protected:
    void f631230(const Toshi::TVector3& point, float height);
    void f631d40();
    void f631ee0();
};

#endif
