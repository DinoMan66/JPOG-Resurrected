// ADialogUpgradeField (SimJP.exe): a dialog field that shows an upgrade.
#ifndef ADIALOGUPGRADEFIELD_H
#define ADIALOGUPGRADEFIELD_H
#include "TObject.h"

class PProperties;

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogUpgradeField : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogUpgradeField)

public:
    virtual void Update(AUnit* unit);
    virtual bool Deserialise(const char* name, const PProperties* properties);
};

#endif
