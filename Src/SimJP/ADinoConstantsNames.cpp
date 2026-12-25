// ADinoConstants: the names of the groups.
#include "ADinoConstants.h"
#include "TSystem.h"

Toshi::TLString ADinoConstants::GetDinoClassEatGroupName(DinoClassEatGroup group)
{
    return Toshi::TSystem::GetLocale()->Get(DinoClassEatGroupNames[group]);
}

Toshi::TLString ADinoConstants::GetItemScoreName(ItemScore score)
{
    return Toshi::TSystem::GetLocale()->Get(ItemScoreNames[score]);
}
