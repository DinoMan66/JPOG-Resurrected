// ASimpleAnimation (SimJP.exe): a building animation of one part.
#ifndef ASIMPLEANIMATION_H
#define ASIMPLEANIMATION_H
#include "ABuildingAnimation.h"
#include "TObject.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ASimpleAnimation : public ABuildingAnimation
{
    TOSHI_DECLARE_CLASS(ASimpleAnimation)

public:
    virtual ~ASimpleAnimation();

public:
    ASimpleAnimation();

private:
    /* 0x0C */ Toshi::TPCString m_oAnimation;
    /* 0x10 */ unsigned char m_ucFlags;
    /* 0x11 */ unsigned char m_unk11[3];

public:
    virtual void Play();

public:
    virtual void Stop();

public:
    virtual bool DoesMatchAnimationName(Toshi::TCString const &);

protected:
    virtual void Create(AUnitBuilding &, int, PProperties const *);
};

#endif
