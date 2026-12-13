// ADinoPerception: what a dinosaur perceives.
#include "ADinoPerception.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoPerception)

void ADinoPerception::ExcludeUnitTemporary(const AUnit& unit, const AUnit& other)
{
}

bool __stdcall ADinoPerception::DefaultCmpFn(const AUnit&, const AUnit&, const AUnit*, bool&)
{
    return true;
}

float ADinoPerception::GetTerritoryRating(const AUnit& unit) const
{
    return 0.0f;
}

void ADinoPerception::ForceRefresh()
{
    m_bRefresh = true;
}
