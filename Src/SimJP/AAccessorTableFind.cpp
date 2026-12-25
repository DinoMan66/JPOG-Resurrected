// AAccessorTable: small functions.
#include "AAccessorTable.h"

ABaseAccessor* AAccessorTable::FindAccessor(const Toshi::TPCString& name)
{
    ABaseAccessor key(name);
    Toshi::TArray<ABaseAccessor*>::Iterator it = m_oAccessors.Find(&key);
    return it.IsValid() ? *it : 0;
}

void AAccessorTable::AddAccessor(ABaseAccessor* accessor)
{
    m_oAccessors.Add(accessor);
}
