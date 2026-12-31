// ADialogLabelField: what a dialog file says about it.
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TLString.h"
#include "TNewDelete.h"
#include "TSystem.h"

// The format as plain or as localised text, and the texts that the values of the field stand for
bool ADialogLabelField::Deserialise(const char* name, const PProperties* properties)
{
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_oFormat = pool->Get("format");
    static Toshi::TPCString s_oLabels = pool->Get("labels");
    const PPropertyValue* value = properties->GetOptionalProperty(s_oFormat, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        m_oFormat = locale->GetTemporary(Toshi::TWString(Toshi::TCString(value->GetTPCString()->GetString(0))));
    }
    value = properties->GetOptionalProperty(s_oFormat, PPropertyValue::TYPE_TLSTRING);
    if (value)
    {
        m_oFormat = value->GetTLString();
    }
    value = properties->GetOptionalProperty(s_oLabels, PPropertyValue::TYPE_ARRAY);
    if (value)
    {
        PPropertyValueArray* labels = value->GetArray();
        m_iNumTexts = labels->Count();
        m_pTexts = new Toshi::TLString[m_iNumTexts];
        for (int i = 0; i < m_iNumTexts; i++)
        {
            m_pTexts[i] = (*labels)[i].GetTLString();
        }
    }
    return ADialogField::Deserialise(name, properties);
}
