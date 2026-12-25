// TGUIPropertySpecSimple: the property spec that forwards set / get / validate to member functions of the object.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIPropertySpecSimple.h"
#include "PPropertyValue.h"

namespace Toshi {

// name: ??0TGUIPropertySpecSimple@Toshi@@QAE@ABVTPCString@1@P8TGUIDeserialisable@1@AEXABVPPropertyValue@@@ZP831@BE?AV4@XZPBVTClass@1@_N4H@Z
TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type,
                                               bool autoInstall, const TClass* sourceClass, int sortHint)
    : TGUIPropertySpec(name, type, autoInstall, sourceClass, sortHint), m_pSetter(setter), m_pGetter(getter)
{
}

// name: ??0TGUIPropertySpecSimple@Toshi@@QAE@ABVTPCString@1@P8TGUIDeserialisable@1@AEXABVPPropertyValue@@@ZP831@BE?AV4@XZPBVTClass@1@_N4H4@Z
TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type,
                                               bool autoInstall, const TClass* sourceClass, int sortHint,
                                               const TClass* baseClass)
    : TGUIPropertySpec(name, type, autoInstall, sourceClass, sortHint, baseClass), m_pSetter(setter), m_pGetter(getter)
{
}

// name: ??0TGUIPropertySpecSimple@Toshi@@QAE@ABVTPCString@1@P8TGUIDeserialisable@1@AEXABVPPropertyValue@@@ZP831@BE?AV4@XZPBVTClass@1@_N4HHPBQBD@Z
TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPCString& name, Setter setter, Getter getter, const TClass* type,
                                               bool autoInstall, const TClass* sourceClass, int sortHint,
                                               int enumCount, const char* const* enumNames)
    : TGUIPropertySpec(name, type, autoInstall, sourceClass, sortHint, enumCount, enumNames), m_pSetter(setter),
      m_pGetter(getter)
{
}

// name: ??4TGUIPropertySpecSimple@Toshi@@QAEAAV01@ABV01@@Z
TGUIPropertySpecSimple& TGUIPropertySpecSimple::operator=(const TGUIPropertySpecSimple& other)
{
    TGUIPropertySpec::operator=(other);
    m_pSetter = other.m_pSetter;
    m_pGetter = other.m_pGetter;
    m_pValidator = other.m_pValidator;
    return *this;
}

// name: ??0TGUIPropertySpecSimple@Toshi@@AAE@ABV01@@Z
TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TGUIPropertySpecSimple& other)
    : TGUIPropertySpec(other), m_pSetter(other.m_pSetter), m_pGetter(other.m_pGetter), m_pValidator(other.m_pValidator)
{
}

// name: ?validate@TGUIPropertySpecSimple@Toshi@@UBE_NPBVTGUIDeserialisable@2@ABVPPropertyValue@@@Z
bool TGUIPropertySpecSimple::validate(const TGUIDeserialisable* object, const PPropertyValue& value) const
{
    return (object->*m_pValidator)(value);
}

// name: ?get@TGUIPropertySpecSimple@Toshi@@UBE?AVPPropertyValue@@PBVTGUIDeserialisable@2@@Z
PPropertyValue TGUIPropertySpecSimple::get(const TGUIDeserialisable* object) const
{
    return (object->*m_pGetter)();
}

// name: ?set@TGUIPropertySpecSimple@Toshi@@UBEXPAVTGUIDeserialisable@2@ABVPPropertyValue@@@Z
void TGUIPropertySpecSimple::set(TGUIDeserialisable* object, const PPropertyValue& value) const
{
    (object->*m_pSetter)(value);
}

// name: ?Clone@TGUIPropertySpecSimple@Toshi@@UBEPAV12@XZ
TGUIPropertySpecSimple* TGUIPropertySpecSimple::Clone() const
{
    return new TGUIPropertySpecSimple(*this);
}

// name: ??1TGUIPropertySpecSimple@Toshi@@UAE@XZ
TGUIPropertySpecSimple::~TGUIPropertySpecSimple()
{
}

// name: ??0TGUIPropertySpecSimple@Toshi@@QAE@ABVTPCString@1@@Z
TGUIPropertySpecSimple::TGUIPropertySpecSimple(const TPCString& name)
    : TGUIPropertySpec(name), m_pSetter(0), m_pGetter(0)
{
}

} // namespace Toshi
