// AResearchParkHasOpenedRequirement (SimJP.exe)
#include "AResearchParkHasOpenedRequirement.h"
#include "AUnitManager.h"
#include "TSystem.h"
#include "AUnitFactoryUnitType.h"

AResearchParkHasOpenedRequirement::~AResearchParkHasOpenedRequirement()
{
}

bool AResearchParkHasOpenedRequirement::IsSatisfied()
{
    return AUnitManager::GetUnitManager()->GetUnitFactory()->GetUnitType(Toshi::TSystem::GetCStringPool()->Get("WelcCntr"))->m_uiNumUnits > 0;
}
