// AInputMap: the player's control bindings.
#include "AInputMap.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AInputMap)

const PPropertyValue& AInputMap::GetProperty(AInputMap::Property property) const
{
    return reinterpret_cast<const PPropertyValue&>(m_aProperties[property]);
}

unsigned int AInputMap::GetFlags() const
{
    return m_uiFlags;
}

AInputMap* AInputMap::GetInputMap()
{
    return g_84d9c0;
}

bool AInputMap::IsFlagSet(AInputMap::Flag flag) const
{
    return (m_uiFlags & (1 << flag)) != 0;
}

void AInputMap::ClearFlag(AInputMap::Flag flag)
{
    m_uiFlags &= ~(1 << flag);
}

void AInputMap::SetFlag(AInputMap::Flag flag)
{
    m_uiFlags |= 1 << flag;
}

AInputMap::Flag AInputMap::FindFlag(const Toshi::TPCString& name) const
{
    for (int i = 0; i < 2; i++)
    {
        if (name == m_aoFlagNames[i])
        {
            return (Flag)i;
        }
    }
    return (Flag)-1;
}

Toshi::TPCString AInputMap::GetFlagName(AInputMap::Flag flag) const
{
    return m_aoFlagNames[flag];
}

Toshi::TPCString AInputMap::GetPropertyName(AInputMap::Property property) const
{
    return m_aoPropertyNames[property];
}

void AInputMap::SetProperty(AInputMap::Property property, const PPropertyValue& value)
{
    reinterpret_cast<PPropertyValue&>(m_aProperties[property]) = value;
}
