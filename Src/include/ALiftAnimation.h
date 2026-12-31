// ALiftAnimation (SimJP.exe): the animation of a lift.
#ifndef ALIFTANIMATION_H
#define ALIFTANIMATION_H
#include "TPString.h"
#include "ABuildingAnimation.h"
#include "TObject.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class ALiftAnimation : public ABuildingAnimation
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(ALiftAnimation)

public:
    ALiftAnimation();
    virtual ~ALiftAnimation();

public:
    virtual void PathUserExit(AUnit& unit, int exit);

private:
    bool IsFinishedLowering() const;
    bool IsFinishedRaising() const;

private:
    enum
    {
        STATE_RAISING = 2,      // names: callers (RaiseLift, LowerLift)
        STATE_LOWERING = 3
    };

    /* 0x0C */ unsigned int m_uiState : 3;
    unsigned int m_bAnimJustStarted : 1;
    /* 0x10 */ float m_fArrivalLockTime;
    /* 0x14 */ unsigned char m_ucLockedUserCount;
    /* 0x18 */ Toshi::TPCString m_oRaiseAnimation;
    /* 0x1C */ Toshi::TPCString m_oLowerAnimation;

public:
    virtual bool DoesSerialise();

public:
    virtual bool DoesMatchAnimationName(const Toshi::TCString& name);

private:
    /* 0x20 */ float m_fCloseTime;                   // names: strings (LiftCloseTime, LiftMoveTime, LiftArrivalDelay, MaxLiftUsers)
    /* 0x24 */ float m_fMoveTime;
    /* 0x28 */ float m_fArrivalDelay;
    /* 0x2C */ unsigned char m_ucMaxUsers;
public:
    virtual void Update(float);

public:
    virtual int GetPathCodeForName(Toshi::TPCString &);

public:
    virtual bool CanPathUserEnter(AUnit &, int);

public:
    virtual bool CanPathUserExit(AUnit &, int);

public:
    virtual void PathUserEnter(AUnit &, int);

protected:
    virtual void Create(AUnitBuilding &, int, PProperties const *);

private:
    void RaiseLift();

private:
    void LowerLift();
};

#endif
