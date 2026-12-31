// Toshi::TGUIStyleParameterInfo - one parameter a GUI style hands to the widgets that use it (TGuiInterface.dll).
// A style keeps an array of these, one per parameter (TGUIStyle::GetParameterInfo). Each one owns the property spec
// through which a widget reads and writes the parameter (TGUIWidget::Get_style_parameter / Set_style_parameter).
#ifndef TGUISTYLEPARAMETERINFO_H
#define TGUISTYLEPARAMETERINFO_H
#include "TGUIAPI.h"
#include "TObject.h"
#include "TPString.h"
#include "TGUIPropertySpec.h"
#include "PPropertyValue.h"

namespace Toshi {

class TGUIDeserialisable;
class TGUIStyleParameterInfo;
class __multiple_inheritance TGUIWidget;   // two bases: its member pointers are 8 bytes, as the spec's fields show

// The spec of a style parameter: it calls the widget's member functions with the parameter's info.
// The class is not exported (vtable 0x1004ab60); its name is a guess.
class TGUIStyleParameterSpec : public TGUIPropertySpec
{
public:
    typedef void (TGUIWidget::*Setter)(const PPropertyValue& value, TGUIStyleParameterInfo* info);
    typedef PPropertyValue (TGUIWidget::*Getter)(TGUIStyleParameterInfo* info) const;
    typedef bool (TGUIWidget::*Validator)(const PPropertyValue& value, TGUIStyleParameterInfo* info);

    TGUIStyleParameterSpec(const TPCString& name, const TClass* sourceClass, Setter setter, Getter getter)
        : TGUIPropertySpec(name, PPropertyValue::TYPE_UNDEF, false, sourceClass, 0), m_pSetter(setter), m_pGetter(getter)
    {
    }
    virtual ~TGUIStyleParameterSpec();
    virtual TGUIStyleParameterSpec* Clone() const;
    virtual void set(TGUIDeserialisable* object, const PPropertyValue& value) const;
    virtual PPropertyValue get(const TGUIDeserialisable* object) const;
    virtual bool validate(const TGUIDeserialisable* object, const PPropertyValue& value) const;

    Setter m_pSetter;                       // +0x28
    Getter m_pGetter;                       // +0x30
    Validator m_pValidator;                 // +0x38 only copied: the constructor does not set it
    TGUIStyleParameterInfo* m_pOwner;       // +0x40
};

class TGUI_API TGUIStyleParameterInfo
{
public:
    TGUIStyleParameterInfo();
    virtual ~TGUIStyleParameterInfo();
    TGUIStyleParameterInfo& operator=(const TGUIStyleParameterInfo& other);

    TPCString m_oName;                          // +0x04, the parameter's name (TGUIStyle::FindParameter)
    /* 0x08 */ const TClass* m_pType;               // value type, TYPE_UNDEF accepts any
    int m_iIndex;                               // +0x0C, the parameter's position in the style
    /* 0x10 */ TGUIStyleParameterSpec* m_pPropertySpec;
};

} // namespace Toshi
#endif
