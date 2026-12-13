// AAwardTrophyEffect (SimJP.exe): the effect of winning a trophy.
#ifndef AAWARDTROPHYEFFECT_H
#define AAWARDTROPHYEFFECT_H
#include "TObject.h"

class AAwardItem;

using Toshi::TClass;
using Toshi::TObject;

class AAwardEffect : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAwardEffect)

public:
    __declspec(dllexport) virtual ~AAwardEffect() {}
};

class AAwardTrophyEffect : public AAwardEffect
{
    TOSHI_DECLARE_CLASS(AAwardTrophyEffect)

public:
    virtual void OnRetract(AAwardItem* item);
    virtual void OnReceive(AAwardItem* item);

public:
    virtual ~AAwardTrophyEffect();
};

#endif
