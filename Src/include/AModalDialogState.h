// AModalDialogState (SimJP.exe): the state shown while a modal dialog is open.
#ifndef AMODALDIALOGSTATE_H
#define AMODALDIALOGSTATE_H
#include "TObject.h"

class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class AModalDialogState : public Toshi::TObject
{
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
};

#endif
