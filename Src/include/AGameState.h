// AGameState (SimJP.exe): a state of the running game.
#ifndef AGAMESTATE_H
#define AGAMESTATE_H
#include "ARootState.h"
#include "TObject.h"

class AGameController;

using Toshi::TClass;
using Toshi::TObject;

class AGameState : public ARootState
{
    TOSHI_DECLARE_CLASS(AGameState)

public:
    static AGameController* ms_pGameController;

    static AGameController* GetGameController();

public:
    virtual void OnRemoval();

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

protected:
    virtual bool ParentAllowed(ARootState& parent);

public:
    AGameState();
    virtual ~AGameState();
};

#endif
