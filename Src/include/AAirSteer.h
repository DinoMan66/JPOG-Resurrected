// AAirSteer (SimJP.exe): steering of flying units.
#ifndef AAIRSTEER_H
#define AAIRSTEER_H
#include "ASteer.h"

class AAirSteer : public ASteer
{
    TOSHI_DECLARE_CLASS(AAirSteer)

public:
    AAirSteer();

public:
    virtual void SetDesiredSpeed(float);
    virtual float GetSpeedFromModifier(float);
    virtual bool SetSeekOffset(float);
    virtual float GetAngularVelocity();
    virtual float GetSpeedRatio();
    virtual bool SeekConstant();
    virtual const ASteerTraits& GetTraits();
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
    bool ArrivalComplete();
    void SetHardCollisions(bool hard);
    float GetMaxSpeed();
    void RemoveArrival();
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
    virtual bool Imp_SetSpeedModifier(float);
    virtual bool Imp_Update(float);
    virtual void Imp_SetFacing(const Toshi::TVector3& facing);
    virtual bool Imp_SetPosition(const Toshi::TVector3& position);
    virtual void Imp_ClearTarget();
    virtual bool Imp_Create(ASteer&, int);

private:
    /* 0x18 */ Toshi::TVector3 m_oForce;
    /* 0x24 */ unsigned char m_unk24[0x18];
    /* 0x3C */ Toshi::TVector3 m_oPosition;

protected:
    void ClipCoordsToMap(float& x, float& z) const;

    friend class AHelicopterSteer;

private:
    /* 0x48 */ Toshi::TVector3 m_oFacing;
    /* 0x54 */ Toshi::TVector3 m_oVelocity;
    /* 0x60 */ Toshi::TVector3 m_oMovementDir;
    /* 0x6C */ unsigned char m_unk6C[0x190];
    /* 0x1FC */ ASteerTraits m_oTraits;
    /* 0x220 */ unsigned char m_unk220[0xC];
    /* 0x22C */ bool m_bUnk22C;
    /* 0x22D */ unsigned char m_unk22D[0x13];
    /* 0x240 */ bool m_bArrivalComplete;
    /* 0x241 */ unsigned char m_unk241[0xF];
    /* 0x250 */ bool m_bHardCollisions;
    /* 0x251 */ bool m_bUnk251;
    /* 0x252 */ unsigned char m_unk252[0xA];
    /* 0x25C */ float m_fUnk25C;
    /* 0x260 */ float m_fUnk260;
};

#endif
