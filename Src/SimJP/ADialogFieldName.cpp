// ADialogField: the name in the dialog and the name of the value ("name#value").
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogField.h"
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "TSystem.h"
#include "PProperties.h"

ADialogField::ADialogField(const char* name, ValueConverter converter)
    : m_pfnConverter(converter),
      m_pDialog(0)
{
    SetName(name);
}

bool ADialogField::Deserialise(char const* name, PProperties const* properties)
{
    Toshi::TPCString transform = Toshi::TSystem::GetCStringPool()->Get("transform");
    SetName(name);
    const PPropertyValue* value = properties->GetOptionalProperty(transform, PPropertyValue::TYPE_TPCSTRING);
    if (value)
    {
        ValueConverter converter = AGUISystem::GetGUISystem()->GetDialogFieldManager()->FindParamTransformFunction(value->GetTPCString());
        if (converter)
        {
            m_pfnConverter = converter;
        }
    }
    return true;
}

void ADialogField::SetName(const char* name)
{
    AGUISystem::GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oGUIName = pool->Get(name);
    const char* separator = Toshi::TSystem::StringFindChar(name, '#');
    if (separator)
    {
        Toshi::TCString variable;
        variable.Copy(name, separator - name);
        m_oVarName = pool->Get(variable);
    }
    else
    {
        m_oVarName = m_oGUIName;
    }
}
