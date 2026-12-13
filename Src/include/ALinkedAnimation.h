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
    virtual bool CanPathUserEnter(AUnit& unit, int entrance);
    virtual bool CanPathUserExit(AUnit& unit, int exit);

private:
    /* 0x0C */ Toshi::TPCString m_oAnimation;
};

#endif
