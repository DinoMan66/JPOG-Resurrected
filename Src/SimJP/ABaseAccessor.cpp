// ABaseAccessor: one named property of a class that can be read or changed.
#include "ABaseAccessor.h"

ABaseAccessor* ABaseAccessor::Clone()
{
    return 0;
}

bool ABaseAccessor::CallAccessModify(Toshi::TObject* object, const PPropertyValue& value)
{
    return false;
}

bool ABaseAccessor::CallAccessCanModify(Toshi::TObject* object, bool& visible, bool& enabled)
{
    return false;
}

bool ABaseAccessor::CallAccessSet(Toshi::TObject* object, const PPropertyValue& value)
{
    return false;
}

bool ABaseAccessor::CallAccessGet(Toshi::TObject* object, PPropertyValue& value)
{
    return false;
}

const Toshi::TPCString& ABaseAccessor::GetName() const
{
    return m_oName;
}
