// AIndexedAccessor: an accessor that passes indices to the member functions it calls.
#include "ABaseAccessor.h"
#include "TNewDelete.h"

AIndexedAccessor::~AIndexedAccessor()
{
}

ABaseAccessor* AIndexedAccessor::Clone()
{
    return new AIndexedAccessor(m_oName->GetString(0), m_aiIndices, m_iNumIndices, m_pfnGet, m_pfnSet, m_pfnCanModify, m_pfnModify);
}

bool AIndexedAccessor::CallAccessModify(Toshi::TObject* object, const PPropertyValue& value)
{
    if (m_pfnModify)
    {
        (object->*m_pfnModify)(m_aiIndices, m_iNumIndices, value);
        return true;
    }
    return false;
}

bool AIndexedAccessor::CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled)
{
    if (m_pfnCanModify)
    {
        (object->*m_pfnCanModify)(m_aiIndices, m_iNumIndices, visible, enabled);
        return true;
    }
    return false;
}

bool AIndexedAccessor::CallAccessSet(Toshi::TObject* object, const PPropertyValue& value)
{
    if (m_pfnSet)
    {
        (object->*m_pfnSet)(m_aiIndices, m_iNumIndices, value);
        return true;
    }
    return false;
}

bool AIndexedAccessor::CallAccessGet(Toshi::TObject* object, PPropertyValue& value)
{
    if (m_pfnGet)
    {
        (object->*m_pfnGet)(m_aiIndices, m_iNumIndices, value);
        return true;
    }
    return false;
}
