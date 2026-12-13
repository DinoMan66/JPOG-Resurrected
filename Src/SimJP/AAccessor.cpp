// AAccessor (SimJP.exe): an accessor that calls member functions.
#include "ABaseAccessor.h"

bool AAccessor::CallAccessModify(Toshi::TObject* object, const PPropertyValue& value)
{
    if (m_pfnModify)
    {
        (object->*m_pfnModify)(value);
        return true;
    }
    return false;
}

bool AAccessor::CallAccessSet(Toshi::TObject* object, const PPropertyValue& value)
{
    if (m_pfnSet)
    {
        (object->*m_pfnSet)(value);
        return true;
    }
    return false;
}

bool AAccessor::CallAccessGet(Toshi::TObject* object, PPropertyValue& value)
{
    if (m_pfnGet)
    {
        (object->*m_pfnGet)(value);
        return true;
    }
    return false;
}
