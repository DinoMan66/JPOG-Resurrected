// ADialogField (SimJP.exe): one field of a dialog about a unit.
#ifndef ADIALOGFIELD_H
#define ADIALOGFIELD_H
#include "TObject.h"
#include "TPString.h"

class PProperties;

class AGameDialog;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogField : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADialogField)

public:
    AGameDialog* GetDialog() const;
    virtual void Update(AUnit* unit);
    virtual void Connect(AGameDialog* dialog);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ Toshi::TPCString m_oGUIName;
    /* 0x14 */ Toshi::TPCString m_oVarName;
    /* 0x18 */ unsigned char m_unk18[0x4];
    /* 0x1C */ AGameDialog* m_pDialog;

public:
    Toshi::TPCString GetVarName() const;
    Toshi::TPCString GetGUIName() const;

public:
    virtual bool Deserialise(char const*, PProperties const*);
};

#endif
