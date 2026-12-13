// ARoadAddonType: a kind of thing placed along a road.
#include "ARoadAddonType.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadAddonType)

AUnitFactoryUnitType* ARoadAddonType::GetUnitFactoryType()
{
    return m_pUnitFactoryType;
}

int ARoadAddonType::GetParticleType()
{
    return m_iParticleType;
}

int ARoadAddonType::GetAutoWeight()
{
    return m_iAutoWeight;
}

ARoadAddonType::PositionStyle ARoadAddonType::GetPositionStyle()
{
    return m_ePositionStyle;
}

AModel* ARoadAddonType::GetModelFile()
{
    if (!m_pModelFile)
        LoadModelFile();
    return m_pModelFile;
}
