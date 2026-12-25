// ADNAItem: a fossil or amber sample in the park's collection.
#include "ADNAItem.h"

bool ADNAItem::IsFossilOrAmber() const
{
    if (m_eType == 1 || m_eType == 0)
    {
        return true;
    }
    return false;
}

void ADNAItem::operator delete(void* p)
{
    ms_oFreelist.Delete(p);
}

