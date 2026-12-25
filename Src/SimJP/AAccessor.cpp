// AAccessor (SimJP.exe): an accessor that calls member functions.
// The constructors and destructor of its base class ABaseAccessor are here too: the original calls and inlines
// them from the same file.
#define TOSHI_STRING_ASSIGN_NOT_INLINED   // MATCHING_NOTES #21
#include "ABaseAccessor.h"
#include "TNewDelete.h"
#include "TSystem.h"

ABaseAccessor::ABaseAccessor(const char* name)
{
    m_oName = Toshi::TSystem::GetCStringPool()->Get(name);
}

AAccessor::AAccessor(const char* name, GetFunction get, SetFunction set, CanModifyFunction canModify, SetFunction modify)
    : ABaseAccessor(name), m_pfnGet(get), m_pfnSet(set), m_pfnCanModify(canModify), m_pfnModify(modify)
{
}

ABaseAccessor* AAccessor::Clone()
{
    return new AAccessor(m_oName->GetString(0), m_pfnGet, m_pfnSet, m_pfnCanModify, m_pfnModify);
}

bool AAccessor::CallAccessModify(Toshi::TObject* object, const PPropertyValue& value)
{
    if (m_pfnModify)
    {
        (object->*m_pfnModify)(value);
        return true;
    }
    return false;
}

bool AAccessor::CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled)
{
    if (m_pfnCanModify)
    {
        (object->*m_pfnCanModify)(visible, enabled);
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

AAccessor::~AAccessor()
{
}

ABaseAccessor::~ABaseAccessor()
{
}

ABaseAccessor::ABaseAccessor(const Toshi::TPCString& name)
{
    m_oName = name;
}
