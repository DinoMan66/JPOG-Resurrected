// ADialogCommandField (SimJP.exe): a dialog field that runs a command.
#ifndef ADIALOGCOMMANDFIELD_H
#define ADIALOGCOMMANDFIELD_H
#include "ADialogField.h"
#include "TObject.h"

class PProperties;

class PPropertyValue;
class PGUIButton;

namespace Toshi
{
class TGUIActionEvent;
}

using Toshi::TClass;
using Toshi::TObject;

class ADialogCommandField : public ADialogField
{
    TOSHI_DECLARE_CLASS(ADialogCommandField)

public:
    ADialogCommandField();
    ADialogCommandField(const char* name);
    virtual ~ADialogCommandField();

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled);

public:
    virtual bool Deserialise(char const*, PProperties const*);

private:
    /* 0x20 */ Toshi::TListener<ADialogCommandField, PGUIButton, Toshi::TGUIActionEvent> m_oActionListener;
    /* 0x34 */ PGUIButton* m_pButton;
public:
    virtual void Connect(AGameDialog *);

public:
    virtual void Update(AUnit *);

public:
    static bool __stdcall OnActionEvent(ADialogCommandField *, PGUIButton *, Toshi::TGUIActionEvent *);
};

#endif
