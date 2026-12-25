// ASimpleAnimation: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ASimpleAnimation.h"
#include "AUnitFactoryUnitType.h"

void ASimpleAnimation::Create(AUnitBuilding& building, int index, const PProperties* properties)
{
    ABuildingAnimation::Create(building, index, properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_oAnimation, "Name", properties);
    int flags = 0;
    AUnitFactoryUnitType::GetUnitAttribute(flags, "Flags", properties);
    m_ucFlags = static_cast<unsigned char>(flags);
    // the name of a looping animation ends in _lp
    if (!m_oAnimation->IsEmpty() && m_oAnimation->Find("_lp", 0) != -1)
    {
        m_ucFlags |= 2;
    }
    if (m_ucFlags & 1)
    {
        Play();
    }
}
