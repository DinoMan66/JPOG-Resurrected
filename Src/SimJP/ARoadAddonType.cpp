// ARoadAddonType: a kind of thing placed along a road.
#include "ARoadAddonType.h"
#include "TNewDelete.h"

ARoadAddonType::ARoadAddonType()
{
    m_pModelFile = 0;
    m_ePositionStyle = static_cast<PositionStyle>(0);
    m_iAutoWeight = 0;
    m_iParticleType = 11;
    m_pUnitFactoryType = 0;
}
