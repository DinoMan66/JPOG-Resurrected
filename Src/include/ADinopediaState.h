// ADinopediaState (SimJP.exe): the state that shows the dinopedia.
#ifndef ADINOPEDIASTATE_H
#define ADINOPEDIASTATE_H
#include "AModalDialogState.h"
#include "TObject.h"

class ARootState;

using Toshi::TClass;
using Toshi::TObject;

class ADinopediaState : public AModalDialogState
{
    TOSHI_DECLARE_CLASS(ADinopediaState)

public:
    virtual bool ParentAllowed(ARootState& parent);
    virtual bool OnUpdate(float deltaTime);

public:
    virtual ~ADinopediaState();
};

#endif
