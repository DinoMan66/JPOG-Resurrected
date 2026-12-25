// PProperties: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PPROPERTYPARSER_EXPORTS
#define TOSHI_NEWDELETE_OUTOFLINE
#include "TNewDelete.h"
#include "PProperties.h"
#include "TSystem.h"

void PProperties::PutProperty(const PPropertyName& name, const PPropertyValue& value)
{
    m_oPropertySet.InsertTail(new PProperty(name, value));
    m_iPropertyCount++;
}

void PProperties::PutPropertyUnique(const PPropertyName& name, const PPropertyValue& value)
{
    for (TQList<PProperty>::Iterator it = m_oPropertySet.Begin(); it != m_oPropertySet.End(); ++it)
    {
        if (it->GetName() == name)
        {
            it->SetValue(value);
            return;
        }
    }
    m_oPropertySet.InsertTail(new PProperty(name, value));
    m_iPropertyCount++;
}

const PPropertyValue* PProperties::GetRequiredProperty(const TPCString& name, const TClass* type) const
{
    const PPropertyValue* value = GetProperty(PPropertyName(name));
    if (!value)
        return 0;
    if (value->GetType() != type)
        return 0;
    return value;
}

const PPropertyValue* PProperties::GetRequiredProperty(const TPCString& name, const TPCString& subName, const TClass* type) const
{
    const PPropertyValue* value = GetProperty(PPropertyName(name, subName));
    if (!value)
        return 0;
    if (value->GetType() != type)
        return 0;
    return value;
}

const PPropertyValue* PProperties::GetRequiredProperty(const TPCString& name, int index, const TClass* type) const
{
    const PPropertyValue* value = GetProperty(name, index);
    if (!value)
        return 0;
    if (value->GetType() != type)
        return 0;
    return value;
}
