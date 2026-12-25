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
    enum { NUM_STATES = 50 };

    AAnimatableObjectType();
    virtual ~AAnimatableObjectType();
    bool AddAnimation(const Toshi::TCString& name, unsigned int animationID);

public:
    const AAnimationState* GetState(OBJECT_ANIM_STATES state) const;
    AAnimationState* GetState(OBJECT_ANIM_STATES state);

private:
    /* 0x04 */ AAnimationState* m_apStates[NUM_STATES];

public:
    static const char* ms_apStateNames[];       // name: guess (AddAnimation compares a file name with them)
    static OBJECT_ANIM_STATES __stdcall FindState(Toshi::TCString &);

public:
    void DumpStates() const;
};

#endif
