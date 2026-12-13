// ASafariSteer (SimJP.exe): steering of the safari jeep. Member names follow the accessors.
#ifndef ASAFARISTEER_H
#define ASAFARISTEER_H
#include "ASteer.h"

class ASafariSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(ASafariSteer)

public:
    enum JeepFlags { };

    ASafariSteer();

    const float& GetRPMs();
    const float& GetCurrentTraction();
    bool IsAvoidState(const int& state);
    bool IsSteerState(const int& state);
    void ResetFuel();
    bool HasFuelLeft();
    void WantsUserControl(bool wants);
    void SetFleeState();
    bool IsFlagSet(JeepFlags flag);
    void RemoveFlag(JeepFlags flag);
    void SetFlag(JeepFlags flag);
    bool IsAtRestPoint();
    void StopSteeringEffect();
    bool IsRideComplete();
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
    virtual bool SeekConstant();
    virtual void SetSpeed(float);
    virtual float GetSpeed();
    virtual void SetPosition(Toshi::TVector3& position);
    virtual void GetFacingDir(Toshi::TVector3& direction);
    virtual Toshi::TVector3 GetMovementDir();
    virtual void GetMovementDir(Toshi::TVector3& direction);
    float GetNormalisedFuelLeft();
    virtual Toshi::TVector3 GetDesiredPosition();
    virtual Toshi::TVector3 GetFacingDir();
    virtual const ASteerTraits& GetTraits();
    virtual bool Command_SetUserControl(bool userControl);
    virtual bool Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3* facing);
    virtual void SetDesiredPosition(Toshi::TVector3& position);
    virtual void SetFacingDir(Toshi::TVector3& direction);
    virtual void GetPosition(Toshi::TVector3& position);
    virtual Toshi::TVector3 GetVelocity();
    virtual Toshi::TVector3 GetPosition();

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
    virtual bool Imp_Create(ASteer&, int);
    virtual float Imp_GetCollisionRadius();
    virtual void Imp_Draw();
    virtual bool Imp_Command_SetAvoidUnit(AUnit&, float, bool);
    virtual bool Imp_Command_StandStill();
    virtual bool Imp_Command_SetTargetPoint(const Toshi::TVector3& point, const Toshi::TVector3*);

private:
    void f643240();

    const Toshi::TVector3& GetRestPoint();
    void SetAvoidState(const int& state);
    void SetSteerState(const int& state);
    Toshi::TVector3 CalculateVehicleMomentum(const float&);
    void DetermineGearSpeeds(const float&);
    void UpdateRPM();
    void ClipToTerrain(Toshi::TVector3&);
    float MaxTurnRate();
    void StopAndWait();
    void CreateGarageColliders();

    /* 0x18 */ Toshi::TVector3 m_oPosition;
    /* 0x24 */ Toshi::TVector3 m_oFacing;
    /* 0x30 */ unsigned char m_unk30[4];
    /* 0x34 */ float m_fTraction;
    /* 0x38 */ float m_fRPMs;
    /* 0x3C */ unsigned char m_unk3C[0x18];
    /* 0x54 */ float m_fUnk54;
    /* 0x58 */ unsigned char m_unk58[0x34];
    /* 0x8C */ Toshi::TVector3 m_oDesiredPosition;
    /* 0x98 */ float m_fAngularVelocity;
    /* 0x9C */ unsigned char m_unk9C[4];
    /* 0xA0 */ float m_fSpeed;
    /* 0xA4 */ float m_fMaxTurnRate;
    /* 0xA8 */ ASteerTraits* m_pTraits;
    /* 0xAC */ bool m_bSteeringEffect;
    /* 0xAD */ bool m_bAtDesiredPosition;
    /* 0xAE */ unsigned char m_unkAE[0xE];
    /* 0xBC */ bool m_bRideComplete;
    /* 0xC0 */ Toshi::TVector3 m_oRestPoint;
    /* 0xCC */ int m_iSteerState;
    /* 0xD0 */ int m_iAvoidState;
    /* 0xD4 */ int m_iPreviousSteerState;
    /* 0xD8 */ unsigned int m_uiFlags;
    /* 0xDC */ unsigned char m_unkDC[4];
    /* 0xE0 */ float m_fFuel;
    /* 0xE4 */ float m_fMaxFuel;
    /* 0xE8 */ unsigned char m_unkE8[0x270];

    static float ms_fImpassableWaterDepth;
    static float ms_fImpassableMountainHeight;
};

#endif
