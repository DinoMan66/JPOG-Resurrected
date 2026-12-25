// AManualInteraction (SimJP.exe): an interaction driven by hand.
#ifndef AMANUALINTERACTION_H
#define AMANUALINTERACTION_H
#include "ASteerInteractions.h"

class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class AManualInteraction : public ASteerInteraction
{
    TOSHI_DECLARE_CLASS(AManualInteraction)

public:
    AManualInteraction(ASteer* steer);
    virtual ~AManualInteraction();
    void SetFinished();
    virtual void Update(float deltaTime, ASteer* steer);
    virtual bool IsFinished(ASteer* steer);

private:
    /* 0x0C */ bool m_bFinished;

public:
    virtual void CancelInteraction(ASteer*);
};

#endif
