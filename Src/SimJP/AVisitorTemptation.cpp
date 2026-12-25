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

AVisitorTemptation::AVisitorTemptation()
{
    Clear();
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

bool AVisitorTemptation::Set(const AVisitorTemptation& other, bool& urgent)
{
    bool changed = false;
    urgent = false;
    for (int i = 0; i < 9; i++)
    {
        if (m_aucValues[i] != other.m_aucValues[i])
        {
            changed = true;
            if (other.m_aucValues[i] < m_aucValues[i] && (i == 6 || i == 7))
            {
                urgent = true;
            }
            m_aucValues[i] = other.m_aucValues[i];
        }
    }
    return changed;
}

bool AVisitorTemptation::AddEffect(const AVisitorTemptation& other, int distance, bool onlyBasicNeeds)
{
    bool changed = false;
    for (unsigned int i = 0; i < NUM_TYPES; i++)
    {
        int value = other.m_aucValues[i] - distance;
        if (value < 0)
        {
            value = 0;
        }
        if (value > m_aucValues[i] && (!onlyBasicNeeds || (i != 6 && i != 7)))
        {
            changed = true;
            m_aucValues[i] = value;
        }
    }
    return changed;
}
