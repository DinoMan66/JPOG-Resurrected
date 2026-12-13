// ARoadPairInteraction (SimJP.exe): the steering interaction with a pair of road points.
#ifndef AROADPAIRINTERACTION_H
#define AROADPAIRINTERACTION_H
#include "ARegisteredClasses.h"

class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class ARoadPairInteraction : public ASteerInteraction
{
    TOSHI_DECLARE_CLASS(ARoadPairInteraction)

public:
    virtual bool IsFinished(ASteer* steer);

private:
    /* 0x0C */ int m_iState;

protected:
    virtual void CancelInteraction(ASteer*);
};

#endif
