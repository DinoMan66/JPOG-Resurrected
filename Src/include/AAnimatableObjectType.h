// AAnimatableObjectType (SimJP.exe): a kind of animatable object and its animation states.
#ifndef AANIMATABLEOBJECTTYPE_H
#define AANIMATABLEOBJECTTYPE_H
#include "TObject.h"
#include "AAnimatableObject.h"

class AAnimationState;
using Toshi::TClass;
using Toshi::TObject;

class AAnimatableObjectType : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimatableObjectType)

public:
    const AAnimationState* GetState(OBJECT_ANIM_STATES state) const;
    AAnimationState* GetState(OBJECT_ANIM_STATES state);

private:
    /* 0x04 */ const AAnimationState* m_apStates[1];
};

#endif
