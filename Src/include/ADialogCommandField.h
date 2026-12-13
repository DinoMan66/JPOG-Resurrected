// ADialogCommandField (SimJP.exe): a dialog field that runs a command.
#ifndef ADIALOGCOMMANDFIELD_H
#define ADIALOGCOMMANDFIELD_H
#include "ADialogField.h"
#include "TObject.h"

class PProperties;

class PPropertyValue;

using Toshi::TClass;
using Toshi::TObject;

class ADialogCommandField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogCommandField)

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

public:
    virtual bool Deserialise(char const*, PProperties const*);
};

#endif
