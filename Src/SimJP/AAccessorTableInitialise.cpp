// AAccessorTable::Initialise: starts a table with copies of another table's accessors.
#include "AUnit.h"

void AAccessorTable::Initialise(AAccessorTable* baseTable)
{
    if (baseTable)
    {
        int count = baseTable->m_oAccessors.Count();
        m_oAccessors.SetCapacity(count);
        for (int i = 0; i < count; i++)
        {
            m_oAccessors.Add(baseTable->m_oAccessors[i]->Clone());
        }
    }
}
