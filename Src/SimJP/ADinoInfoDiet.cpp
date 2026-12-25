// ADinoInfo: the name of the diet and destruction.
#include "ADinoInfo.h"
#include "ADinoConstants.h"
#include "TSystem.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"

Toshi::TLString ADinoInfo::GetDietName() const
{
    return Toshi::TSystem::GetLocale()->Get(ADinoConstants::DinoClassEatGroupNames[GetFoodGroup()]);
}
