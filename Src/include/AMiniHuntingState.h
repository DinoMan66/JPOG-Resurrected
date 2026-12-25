// AMiniHuntingState (SimJP.exe): the hunting mini game.
#ifndef AMINIHUNTINGSTATE_H
#define AMINIHUNTINGSTATE_H
#include "AMiniGameState.h"
#include "TObject.h"
#include "TVector.h"

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AMiniHuntingState : public AMiniGameState
{
    TOSHI_DECLARE_CLASS(AMiniHuntingState)

protected:
    virtual bool ShotTarget(AUnit* unit, const Toshi::TVector3& position, AMiniGameState::UnitShotPosition shotPosition);
    void ShowActualWeapons(bool show);

private:
    void UpdateContextButtons();

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnInsertion();

public:
    AMiniHuntingState(AUnit* unit);
    virtual ~AMiniHuntingState();
public:
    virtual bool OnUpdate(float);
};

#endif
