// ADialogField (SimJP.exe): one field of a dialog about a unit.
#ifndef ADIALOGFIELD_H
#define ADIALOGFIELD_H
#include "TObject.h"
#include "TPString.h"
#include "TNodeList.h"
#include "PPropertyValue.h"

class PProperties;

class AGameDialog;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADialogField : public Toshi::TObject, public Toshi::TNodeList<ADialogField>::TNode
{
    TOSHI_DECLARE_CLASS(ADialogField)

public:
    // Turns the unit's value into what the field shows
    typedef void (__stdcall *ValueConverter)(const PPropertyValue& value, PPropertyValue& shown);

    // In-class inline: the original never calls it out of line (ADialogLabelField's default constructor builds it in place).
    __declspec(dllexport) ADialogField()
        : m_pfnConverter(0),
          m_pDialog(0)
    {
    }
    ADialogField(const char* name, ValueConverter converter);
    AGameDialog* GetDialog() const;

    // In-class inline: the destructors of the field classes have it in place.
    __declspec(dllexport) virtual ~ADialogField()
    {
    }

protected:
    void SetName(const char* name);

    /* 0x10 */ Toshi::TPCString m_oGUIName;
    /* 0x14 */ Toshi::TPCString m_oVarName;
    /* 0x18 */ ValueConverter m_pfnConverter;    // name: guess (Update calls it)
    /* 0x1C */ AGameDialog* m_pDialog;

public:
    // In-class inline: the original reads the names directly.
    __declspec(dllexport) Toshi::TPCString GetVarName() const
    {
        return m_oVarName;
    }
    __declspec(dllexport) Toshi::TPCString GetGUIName() const
    {
        return m_oGUIName;
    }
    // virtual functions in the original vtable order
    virtual bool Deserialise(char const*, PProperties const*);
    virtual void Connect(AGameDialog* dialog);
    virtual void Update(AUnit* unit);

    // Declared after the virtual Update: ICC gives an overloaded name the vtable slot of its first declaration.
    // Shows a value, after the field's converter has changed it
    __declspec(dllexport) void Update(const PPropertyValue& value, bool visible, bool enabled)
    {
        if (m_pfnConverter)
        {
            PPropertyValue shown;
            m_pfnConverter(value, shown);
            UpdateImpl(shown, visible, enabled);
        }
        else
        {
            UpdateImpl(value, visible, enabled);
        }
    }

protected:
    virtual void UpdateImpl(const PPropertyValue& value, bool visible, bool enabled) = 0;
};

#endif
