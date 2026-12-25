// ARoadAddonInteraction (SimJP.exe): the steering interaction with a road add-on.
#ifndef AROADADDONINTERACTION_H
#define AROADADDONINTERACTION_H
#include "ASteerInteractions.h"

class ARoadPoint;
class ASteer;

using Toshi::TClass;
using Toshi::TObject;

class ARoadAddonInteraction : public ASteerInteraction
{
    TOSHI_DECLARE_CLASS(ARoadAddonInteraction)

public:
    ARoadAddonInteraction(ASteerInteractionNode* node, ASteer* steer, ARoadPoint* roadPoint, ANamedAnimation animation, bool loop, float duration);
    virtual ~ARoadAddonInteraction();
    virtual void Update(float deltaTime, ASteer* steer);
    virtual bool IsFinished(ASteer* steer);

protected:
    virtual void CancelInteraction(ASteer* steer);

private:
    /* 0x0C */ int m_iState;
    /* 0x10 */ ANamedAnimation m_oAnimation;        // names: caller (Update)
    /* 0x1C */ bool m_bLoop;
    /* 0x20 */ Toshi::TVector3 m_oPosition;
    /* 0x2C */ Toshi::TVector3 m_oFacing;
};


class __declspec(dllexport) ARoadRestAddonInteraction : public ARoadAddonInteraction
{
    TOSHI_DECLARE_CLASS(ARoadRestAddonInteraction)

public:
    ARoadRestAddonInteraction(ASteerInteractionNode* node, ASteer* steer, ARoadPoint* roadPoint, ANamedAnimation animation, bool loop, float duration);
    virtual void Update(float deltaTime, ASteer* steer);

private:
    /* 0x38 */ float m_fTarget;                 // name: guess (Update compares the visitor's value with it)
};

#endif
