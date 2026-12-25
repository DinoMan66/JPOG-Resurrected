// AVisibleUnit: component lookups the other members call out of line.
#include "AActiveUnit.h"
#include "AUnitComponent.h"
#include "TNewDelete.h"

const AUnitComponent* AVisibleUnit::GetComponentExactly(const Toshi::TClass& c) const
{
    for (int i = 0; i < m_iNumComponents; i++)
    {
        if (m_ppComponents[i]->GetClass().IsExactly(c))
        {
            return m_ppComponents[i];
        }
    }
    return 0;
}
