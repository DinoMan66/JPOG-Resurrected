// ADialogToggleField (SimJP.exe): a dialog field with two states.
#ifndef ADIALOGTOGGLEFIELD_H
#define ADIALOGTOGGLEFIELD_H
#include "ADialogField.h"
#include "TObject.h"

class PProperties;
class PGUIButton;

namespace Toshi
{
class TGUIActionEvent;
}

class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogToggleField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogToggleField)

public:
    ADialogToggleField();
    ADialogToggleField(const char* name);
    virtual ~ADialogToggleField();

public:
    virtual void Update(AUnit* unit);

public:
    virtual bool Deserialise(char const*, PProperties const*);

private:
    /* 0x20 */ Toshi::TListener<ADialogToggleField, PGUIButton, Toshi::TGUIActionEvent> m_oActionListener;
    /* 0x34 */ PGUIButton* m_pButton;
public:
    virtual void Connect(AGameDialog *);

protected:
    virtual void UpdateImpl(PPropertyValue const &, bool, bool);

protected:
    static bool __stdcall OnActionEvent(ADialogToggleField *, PGUIButton *, Toshi::TGUIActionEvent *);
};

#endif
