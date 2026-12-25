// ADinoInfo: texts.
#include "ADinoInfo.h"
#include "TSystem.h"
#include "ADinoConstants.h"

Toshi::TLString ADinoInfo::GetPeriodName() const
{
    return Toshi::TSystem::GetLocale()->Get(ADinoConstants::PeriodNames[GetPeriod()]);
}
