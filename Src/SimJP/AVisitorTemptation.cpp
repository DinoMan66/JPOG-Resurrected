// AVisitorTemptation: how much something tempts the visitors.
#include "ARoadPoint.h"
#include "AUnitBuilding.h"

unsigned char __stdcall AVisitorTemptation::GetMaxValue()
{
    return ms_ucMaxValue;
}

int AVisitorTemptation::GetValue(TYPES type) const
{
    return m_aucValues[type];
}

void AVisitorTemptation::DebugPrint() const
{
}

void AVisitorTemptation::Clear()
{
    for (int i = 0; i < 9; i++)
        m_aucValues[i] = 0;
}

void AVisitorTemptation::SetValueIfHigher(TYPES type, int value)
{
    if (value < 0)
        value = 0;
    else if (value > 255)
        value = 255;
    if (m_aucValues[type] < value)
        m_aucValues[type] = value;
}

void AVisitorTemptation::SetValue(TYPES type, int value)
{
    if (value < 0)
        value = 0;
    else if (value > 255)
        value = 255;
    m_aucValues[type] = value;
}

AVisitorTemptation& AVisitorTemptation::operator=(const AVisitorTemptation& other)
{
    Assign(other);
    return *this;
}
