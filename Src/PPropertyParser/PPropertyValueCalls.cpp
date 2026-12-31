// 8PPropertyValue, PPropertyValue, PPropertyValueArray: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define PPROPERTYPARSER_EXPORTS
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "TNewDelete.h"
#include "PPropertyValue.h"
#include "PProperties.h"

bool PPropertyValue::operator==(const char* value) const
{
    return m_pType == TYPE_TPCSTRING && GetTPCString().GetCString().Compare(value, -1) == 0;
}

bool PPropertyValue::operator==(const unsigned short* value) const
{
    return m_pType == TYPE_TPWSTRING && GetTPWString().GetWString().Compare(value, -1) == 0;
}

bool PPropertyValue::IsEmpty() const
{
    if (m_pType == TYPE_TPCSTRING) return GetTPCString().IsEmpty();
    else if (m_pType == TYPE_TPWSTRING) return GetTPWString().IsEmpty();
    else if (m_pType == TYPE_TLSTRING) return GetTLString()->IsEmpty();
    else if (m_pType == TYPE_INT) return false;
    else if (m_pType == TYPE_UINT32) return false;
    else if (m_pType == TYPE_FLOAT) return false;
    else if (m_pType == TYPE_BOOL) return false;
    else if (m_pType == TYPE_PROPS) return GetProperties() == 0;
    else if (m_pType == TYPE_PROPNAME) return m_uValue.name == 0 || m_uValue.name->GetName()->IsEmpty();
    else if (m_pType == TYPE_ARRAY) return GetArray() == 0 || GetArray()->m_count == 0;
    else if (m_pType == TYPE_UNDEF) return true;
    return m_uValue.obj == 0;
}

PPropertyValueArray::PPropertyValueArray(PPropertyValue* values, int count)
    : TArray<PPropertyValue>(1, count)
{
    for (int i = 0; i < count; i++)
        m_data[i] = values[i];
}

