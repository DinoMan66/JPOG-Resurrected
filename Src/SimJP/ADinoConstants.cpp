// ADinoConstants (SimJP.exe): names of the fixed dinosaur and item categories.
#include "ADinoConstants.h"
#include "TSystem.h"

Toshi::TLString ADinoConstants::GetDinoClassSizeGroupName(DinoClassSizeGroup group)
{
    return Toshi::TSystem::GetLocale()->Get(g_d3397c[group]);
}

Toshi::TLString ADinoConstants::GetDinoClassName(DinoClass dinoClass)
{
    return Toshi::TSystem::GetLocale()->Get(g_d33964[dinoClass]);
}

Toshi::TLString ADinoConstants::GetItemTypeNameLong(ItemType type)
{
    return Toshi::TSystem::GetLocale()->Get(g_d33950[type]);
}

Toshi::TLString ADinoConstants::GetItemTypeName(ItemType type)
{
    return Toshi::TSystem::GetLocale()->Get(g_d3393c[type]);
}

Toshi::TLString ADinoConstants::GetLocationName(Location location)
{
    return Toshi::TSystem::GetLocale()->Get(g_d33914[location]);
}

Toshi::TLString ADinoConstants::GetPeriodName(Period period)
{
    return Toshi::TSystem::GetLocale()->Get(g_d3390c[period]);
}
