// ADialogToggleField (SimJP.exe): a dialog field with two states.
#ifndef ADIALOGTOGGLEFIELD_H
#define ADIALOGTOGGLEFIELD_H
#include "ADialogField.h"
#include "TObject.h"

class PProperties;

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogToggleField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogToggleField)

public:
    virtual void Update(AUnit* unit);

public:
    virtual bool Deserialise(char const*, PProperties const*);
};

#endif
