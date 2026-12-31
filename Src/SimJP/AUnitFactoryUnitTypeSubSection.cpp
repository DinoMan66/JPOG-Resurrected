// AUnitFactoryUnitType: a section of the properties. In a file of its own: the overloads call it out of line.
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyValue.h"

const PProperties* AUnitFactoryUnitType::GetSubSection(const PPropertyName& name)
{
    const PPropertyValue* value = m_pProperties->GetProperty(name);
    return value == 0 ? 0 : value->GetProperties();
}
