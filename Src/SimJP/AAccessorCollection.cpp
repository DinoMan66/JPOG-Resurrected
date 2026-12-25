// AAccessorCollection: a collection of accessor tables.
#include <stddef.h>
#include "AAccessorCollection.h"

void AAccessorCollection::Clear()
{
    m_iCount = 0;
}

AAccessorCollection::~AAccessorCollection()
{
}

AAccessorCollection::AAccessorCollection()
{
    m_iCount = 0;
}

void AAccessorCollection::AddTable(AAccessorTable* table, Toshi::TObject* object)
{
    if (table)
    {
        m_aEntries[m_iCount].m_pTable = table;
        m_aEntries[m_iCount].m_pObject = object;
        m_iCount++;
    }
}
