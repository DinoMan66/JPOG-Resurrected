// AModalDialogState (SimJP.exe): the state shown while a modal dialog is open.
#ifndef AMODALDIALOGSTATE_H
#define AMODALDIALOGSTATE_H
#include "TObject.h"
#include "ARootState.h"

class ARootState;
class AGameDialog;

using Toshi::TClass;
using Toshi::TObject;

class AModalDialogState : public ARootState
{
    friend class AMission;

    TOSHI_DECLARE_CLASS(AModalDialogState)

public:
    virtual bool ParentAllowed(ARootState& parent);
    virtual bool OnUpdate(float deltaTime);

public:
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

public:
    virtual void OnRemoval();

public:
    AModalDialogState(const Toshi::TClass* dialogClass);
    virtual ~AModalDialogState();

    AGameDialog* GetDialog()
    {
        return m_pDialog;
    }

protected:
    /* 0x48 */ AGameDialog* m_pDialog;     // name: guess (the constructor stores AGUISystem::GetCachedGameDialog here)
public:
    virtual bool ProcessInput(Toshi::TInputInterface::InputEvent const *, AInputMap *);

public:
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

public:
    virtual void OnInsertion();
};

#endif
