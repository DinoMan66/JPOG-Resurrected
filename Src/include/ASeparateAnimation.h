// ASeparateAnimation (SimJP.exe): an animation played on its own object.
#ifndef ASEPARATEANIMATION_H
#define ASEPARATEANIMATION_H
#include "ABuildingAnimation.h"
#include "TObject.h"

class AAnimatableObject;

using Toshi::TClass;
using Toshi::TObject;

class ASeparateAnimation : public ABuildingAnimation
{
    TOSHI_DECLARE_CLASS(ASeparateAnimation)

public:
    AAnimatableObject* GetAnimatableObject();

private:
        /* 0x0C */ AAnimatableObject* m_pAnimatableObject;

public:
    void StopSeparateAnimation(int);

public:
    virtual void Stop();

public:
    void PlaySeparateAnimation(int, bool);

public:
    virtual void Play();
};

#endif
