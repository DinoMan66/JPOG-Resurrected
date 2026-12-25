// ARoadAddonType: creation.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ARoadAddonType.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"

// The particle type of that name (0xB when there is none)
int __stdcall f2bb290(const Toshi::TCString& name);
void ARoadAddonType::Initialise(const PProperties* properties)
{
    AUnitFactoryUnitType::GetUnitAttribute(m_oModelName, "Model", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_iAutoWeight, "Weight", properties);
    Toshi::TPCString style;
    if (AUnitFactoryUnitType::GetUnitAttribute(style, "Style", properties))
    {
        for (int i = 0; i < 4; i++)
        {
            if (style->CompareNoCase(m_aszStyleNames[i], -1) == 0)
            {
                m_ePositionStyle = static_cast<PositionStyle>(i);
                break;
            }
        }
    }
    m_iParticleType = f2bb290(*m_oModelName);
    if (m_iParticleType == 0)
    {
        m_pUnitFactoryType = AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(m_oModelName);
    }
}
