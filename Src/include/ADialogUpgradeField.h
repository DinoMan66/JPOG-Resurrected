// ADialogUpgradeField (SimJP.exe): a dialog field that shows an upgrade.
#ifndef ADIALOGUPGRADEFIELD_H
#define ADIALOGUPGRADEFIELD_H
#include "ADialogField.h"

class PProperties;
class PGUIPanel;

namespace Toshi
{
class TGUITextureSection;
}

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogUpgradeField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogUpgradeField)

public:
    ADialogUpgradeField();
    ADialogUpgradeField(const char* name);
    virtual ~ADialogUpgradeField();
    void Create(const Toshi::TPCString& name, Toshi::TGUITextureSection* icon);
    virtual void Connect(AGameDialog* dialog);

public:
    virtual void Update(AUnit* unit);
    virtual bool Deserialise(const char* name, const PProperties* properties);

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

private:
    /* 0x20 */ PGUIPanel* m_pPanel;
};

#endif
