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

    __declspec(dllexport) static AGameController* GetGameController()
    {
        return ms_pGameController;
    }

public:
    virtual void OnRemoval();

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

protected:
    virtual bool ParentAllowed(ARootState& parent);
    virtual bool ProcessMoreInfo(Toshi::TInputInterface::EventType type);

public:
    AGameState();
    virtual ~AGameState();

protected:
    static int sm_iGCRefCount;     // game states alive; the game controller loads with the first
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();
};

#endif
