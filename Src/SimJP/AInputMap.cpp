// AInputMap: the player's control bindings.
#include "AInputMap.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AInputMap)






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


// New options are read into the map, then written back so that missing entries get their defaults.
bool __stdcall AInputMap::OnOptionLoad(AInputMap* map, AOptions* options, AOptionLoadEvent* event)
{
    map->DeserialiseOptions(*options);
    map->SerialiseOptions(*options);
    return true;
}

AInputMap::Property AInputMap::FindProperty(const Toshi::TPCString& name) const
{
    for (int i = 0; i < 2; i++)
    {
        if (name == m_aoPropertyNames[i])
        {
            return static_cast<Property>(i);
        }
    }
    return static_cast<Property>(-1);
}

// The label is for the player, the name is the one the settings use
void AInputMap::AddInputName(int doodad, int labelID, const char* name)
{
    Toshi::TLString label = Toshi::TSystem::GetLocale()->Get(labelID);
    Toshi::TPCString pooledName = Toshi::TSystem::GetCStringPool()->Get(name);
    m_oDoodadLabels.Insert(doodad, label);
    m_oDoodadNames.Insert(doodad, pooledName);
    m_oNamedDoodads.Insert(pooledName, doodad);
}
