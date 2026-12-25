// ALinkedAnimation (SimJP.exe): an animation linked to a unit.
#ifndef ALINKEDANIMATION_H
#define ALINKEDANIMATION_H
#include "TPString.h"
#include "ABuildingAnimation.h"
#include "TObject.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ALinkedAnimation : public ABuildingAnimation
{
    TOSHI_DECLARE_CLASS(ALinkedAnimation)

public:
    ALinkedAnimation();
    virtual ~ALinkedAnimation();
    virtual bool CanPathUserEnter(AUnit& unit, int entrance);
    virtual bool CanPathUserExit(AUnit& unit, int exit);

private:
    /* 0x0C */ Toshi::TPCString m_oAnimation;
    /* 0x10 */ Toshi::TPCString m_oEndAnimation;       // name: string "EndName"
    /* 0x14 */ unsigned char m_ucFlags;
    /* 0x15 */ unsigned char m_unk15[3];
    /* 0x18 */ float m_fEndWaitPeriod;                 // name: string "EndWaitPeriod"
    /* 0x1C */ float m_fUnk1C;
public:
    virtual void Update(float);

public:
    virtual bool DoesMatchAnimationName(Toshi::TCString const &);

public:
    virtual void PathUserEnter(AUnit &, int);

public:
    virtual void PathUserExit(AUnit &, int);

protected:
    virtual void Create(AUnitBuilding &, int, PProperties const *);
};

#endif
