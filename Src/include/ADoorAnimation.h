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
    ADoorAnimation();
    virtual ~ADoorAnimation();

public:
    virtual bool CanPathUserExit(AUnit& unit, int exit);

private:
    /* 0x0C */ unsigned int m_uiState : 2;         // 0 lowered, 1 raised, 2 going up, 3 going down
    unsigned int m_bBlocksUsers : 1;                // names: caller (CanPathUserEnter)
    unsigned int m_bHoldOpen : 1;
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

private:
    /* 0x1C */ int m_iRaiseSound;            // names: caller (RaiseDoor, LowerDoor)
    /* 0x20 */ int m_iLowerSound;
public:
    virtual void Update(float);

public:
    virtual bool CanPathUserEnter(AUnit &, int);

protected:
    virtual void Create(AUnitBuilding &, int, PProperties const *);
};

#endif
