// ADinoConstants (SimJP.exe): names of the fixed dinosaur and item categories.
#include "ADinoConstants.h"
#include "TSystem.h"

Toshi::TLString ADinoConstants::GetDinoClassSizeGroupName(DinoClassSizeGroup group)
{
    return Toshi::TSystem::GetLocale()->Get(DinoClassSizeGroupNames[group]);
}

Toshi::TLString ADinoConstants::GetDinoClassName(DinoClass dinoClass)
{
    return Toshi::TSystem::GetLocale()->Get(DinoClassNames[dinoClass]);
}

Toshi::TLString ADinoConstants::GetItemTypeNameLong(ItemType type)
{
    return Toshi::TSystem::GetLocale()->Get(ItemTypeNamesLong[type]);
}

Toshi::TLString ADinoConstants::GetItemTypeName(ItemType type)
{
    return Toshi::TSystem::GetLocale()->Get(ItemTypeNames[type]);
}

Toshi::TLString ADinoConstants::GetLocationName(Location location)
{
    return Toshi::TSystem::GetLocale()->Get(LocationNames[location]);
}

Toshi::TLString ADinoConstants::GetPeriodName(Period period)
{
    return Toshi::TSystem::GetLocale()->Get(PeriodNames[period]);
}

ADinoConstants::Rarity ADinoConstants::TranslateRarityName(const Toshi::TPCString& name)
{
    for (int i = 0; i < 3; i++)
    {
        if ((*name).Compare(g_840d40[i], -1) == 0)
        {
            return static_cast<Rarity>(i);
        }
    }
    return static_cast<Rarity>(-1);
}

ADinoConstants::Period ADinoConstants::TranslatePeriodName(const Toshi::TPCString& name)
{
    for (int i = 0; i < 2; i++)
    {
        if ((*name).Compare(g_840d4c[i], -1) == 0)
        {
            return static_cast<Period>(i);
        }
    }
    return static_cast<Period>(-1);
}

ADinoConstants::Location ADinoConstants::TranslateLocationName(const Toshi::TPCString& name)
{
    for (int i = 0; i < 4; i++)
    {
        if ((*name).Compare(g_840d54[i], -1) == 0)
        {
            return static_cast<Location>(i);
        }
    }
    return static_cast<Location>(-1);
}

Toshi::TLString __stdcall ADinoConstants::GetRarityName(ADinoConstants::Rarity rarity)
{
    return Toshi::TSystem::GetLocale()->Get(RarityNames[rarity]);
}
