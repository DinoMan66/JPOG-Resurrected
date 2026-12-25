// ARoadPairInteraction (SimJP.exe): the steering interaction with a pair of road points.
#ifndef AROADPAIRINTERACTION_H
#define AROADPAIRINTERACTION_H
#include "ARegisteredClasses.h"
#include "AAnimatableObject.h"

class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class ARoadPairInteraction : public ASteerInteraction
{
    TOSHI_DECLARE_CLASS(ARoadPairInteraction)

public:
    ARoadPairInteraction(ASteerInteractionNode* node, ASteer* first, ASteer* second);
    virtual bool IsFinished(ASteer* steer);

private:
    /* 0x0C */ int m_iState;
    /* 0x10 */ ANamedAnimation m_oFirstAnimation;       // names: guess (one for each of the two steers)
    /* 0x1C */ ANamedAnimation m_oSecondAnimation;
    /* 0x28 */ int m_unk28;
    /* 0x2C */ int m_unk2C;

protected:
    virtual void CancelInteraction(ASteer*);
public:
    virtual void Update(float, ASteer *);
};

#endif
