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
    return AUnitManager::GetUnitManager()->GetUnitType("WelcCntr")->m_uiNumUnits > 0;
}
