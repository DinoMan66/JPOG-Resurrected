// Toshi::TGUIPropertySpecSimple - a property spec that reads and writes the property through member
// functions of the object (TGuiInterface.dll, vtable 0x1004a680). Size 0x40.
#ifndef TGUIPROPERTYSPECSIMPLE_H
#define TGUIPROPERTYSPECSIMPLE_H
#include "TGUIPropertySpec.h"
class PPropertyValue;
namespace Toshi {
class TGUIDeserialisable;

class TGUI_API TGUIPropertySpecSimple : public TGUIPropertySpec
{
public:
    typedef void (TGUIDeserialisable::*Setter)(const PPropertyValue& value);
    typedef PPropertyValue (TGUIDeserialisable::*Getter)() const;
    typedef bool (TGUIDeserialisable::*Validator)(const PPropertyValue& value) const;

    TGUIPropertySpecSimple(const TPCString& name);
    TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type, bool autoInstall,
                           const TClass* sourceClass, int sortHint);
    TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type, bool autoInstall,
                           const TClass* sourceClass, int sortHint, const TClass* baseClass);
    TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type, bool autoInstall,
                           const TClass* sourceClass, int sortHint, int enumCount, const char* const* enumNames);
    virtual ~TGUIPropertySpecSimple();
    TGUIPropertySpecSimple& operator=(const TGUIPropertySpecSimple& other);

    virtual TGUIPropertySpecSimple* Clone() const;
    virtual void set(TGUIDeserialisable* object, const PPropertyValue& value) const;
    virtual PPropertyValue get(const TGUIDeserialisable* object) const;
    virtual bool validate(const TGUIDeserialisable* object, const PPropertyValue& value) const;

private:
    TGUIPropertySpecSimple(const TGUIPropertySpecSimple& other);

    Setter m_pSetter;           // +0x28
    Getter m_pGetter;           // +0x30
    Validator m_pValidator;     // +0x38 only copied: none of the constructors sets it
};

} // namespace Toshi
#endif
