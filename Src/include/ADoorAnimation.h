// ADoorAnimation (SimJP.exe): the animation of a door on a path.
#ifndef ADOORANIMATION_H
#define ADOORANIMATION_H
#include "ABuildingAnimation.h"
#include "TObject.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class ADoorAnimation : public ABuildingAnimation
{
public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(ADoorAnimation)

public:
    virtual bool CanPathUserExit(AUnit& unit, int exit);

private:
    /* 0x0C */ unsigned int m_uiState : 2;
    /* 0x10 */ unsigned char m_ucRequests;
    /* 0x14 */ Toshi::TPCString m_oRaiseAnimation;
    /* 0x18 */ Toshi::TPCString m_oLowerAnimation;

private:
    void RaiseDoor();

private:
    void LowerDoor();

public:
    void RequestDoorOpen();

public:
    void StopRequestingDoorOpen();

public:
    bool IsFinishedRaising() const;

public:
    bool IsFinishedLowering() const;

public:
    void ForceDoorClosedRepeat();

public:
    void ForceDoorOpenRepeat();

public:
    void ForceDoorClosed();

public:
    void ForceDoorOpen();

public:
    virtual void PathUserExit(AUnit&, int);

public:
    virtual void PathUserEnter(AUnit&, int);

public:
    virtual bool DoesSerialise();

public:
    virtual bool DoesMatchAnimationName(const Toshi::TCString& name);
};

#endif
