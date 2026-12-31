// Toshi::TGUIStyleParameterInfo and the spec it owns.
#include "TGUIStyleParameterInfo.h"
#include "TGUIStyle.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"

namespace Toshi {

TGUIStyleParameterInfo::TGUIStyleParameterInfo()
    : m_pType(PPropertyValue::TYPE_UNDEF), m_iIndex(-1)
{
    m_pPropertySpec = new TGUIStyleParameterSpec(TPCString(), &TGUIStyle::m_sClass, &TGUIWidget::Set_style_parameter,
                                                 &TGUIWidget::Get_style_parameter);
    m_pPropertySpec->m_pOwner = this;
}

TGUIStyleParameterInfo& TGUIStyleParameterInfo::operator=(const TGUIStyleParameterInfo& other)
{
    m_oName = other.m_oName;
    m_pType = other.m_pType;
    *m_pPropertySpec = *other.m_pPropertySpec;
    m_iIndex = other.m_iIndex;
    return *this;
}

TGUIStyleParameterInfo::~TGUIStyleParameterInfo()
{
    delete m_pPropertySpec;
}

TGUIStyleParameterSpec::~TGUIStyleParameterSpec()
{
}

TGUIStyleParameterSpec* TGUIStyleParameterSpec::Clone() const
{
    return new TGUIStyleParameterSpec(*this);
}

void TGUIStyleParameterSpec::set(TGUIDeserialisable* object, const PPropertyValue& value) const
{
    (static_cast<TGUIWidget*>(object)->*m_pSetter)(value, m_pOwner);
}

PPropertyValue TGUIStyleParameterSpec::get(const TGUIDeserialisable* object) const
{
    return (static_cast<const TGUIWidget*>(object)->*m_pGetter)(m_pOwner);
}

bool TGUIStyleParameterSpec::validate(const TGUIDeserialisable* object, const PPropertyValue& value) const
{
    return (const_cast<TGUIWidget*>(static_cast<const TGUIWidget*>(object))->*m_pValidator)(value, m_pOwner);
}

} // namespace Toshi
