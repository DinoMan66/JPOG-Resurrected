// AAccessorCollection: reads and changes a named value through the tables.
#include "AAccessorCollection.h"
#include "AAccessorTable.h"
#include "ABaseAccessor.h"

bool AAccessorCollection::AccessGet(const Toshi::TPCString& name, PPropertyValue& value)
{
    ABaseAccessor* accessor = 0;
    Toshi::TObject* object = 0;
    if (FindAccessor(name, accessor, object))
    {
        return accessor->CallAccessGet(object, value);
    }
    return false;
}

bool AAccessorCollection::AccessSet(const Toshi::TPCString& name, const PPropertyValue& value)
{
    ABaseAccessor* accessor = 0;
    Toshi::TObject* object = 0;
    if (FindAccessor(name, accessor, object))
    {
        return accessor->CallAccessSet(object, value);
    }
    return false;
}

bool AAccessorCollection::AccessCanModify(const Toshi::TPCString& name, bool& visible, bool& enabled)
{
    visible = true;
    enabled = true;
    ABaseAccessor* accessor = 0;
    Toshi::TObject* object = 0;
    if (FindAccessor(name, accessor, object))
    {
        return accessor->CallAccessCanModify(object, visible, enabled);
    }
    return false;
}

bool AAccessorCollection::AccessModify(const Toshi::TPCString& name, const PPropertyValue& value)
{
    ABaseAccessor* accessor = 0;
    Toshi::TObject* object = 0;
    if (FindAccessor(name, accessor, object))
    {
        return accessor->CallAccessModify(object, value);
    }
    return false;
}

bool AAccessorCollection::FindAccessor(const Toshi::TPCString& name, ABaseAccessor*& accessor, Toshi::TObject*& object)
{
    for (int i = 0; i < m_iCount; i++)
    {
        ABaseAccessor* found = m_aEntries[i].m_pTable->FindAccessor(name);
        if (found)
        {
            accessor = found;
            object = m_aEntries[i].m_pObject;
            return true;
        }
    }
    return false;
}
