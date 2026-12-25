// AVisitorTemptation: copying.
#include "AUnitBuilding.h"

// Copies the nine temptation values.
void AVisitorTemptation::Assign(const AVisitorTemptation& other)
{
    for (int i = 0; i < 9; i++)
        m_aucValues[i] = other.m_aucValues[i];
}
