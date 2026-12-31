// AUnitHatchery: the power box beside it.
#include "UnitsClasses.h"

void AUnitHatchery::CreatePowerBoxUnit()
{
    ALocator* locator = m_pAnimatableObject->GetLocatorSet()->GetLocator(ms_coPowerBoxLocatorName);
    Toshi::TVector3 direction = m_pSteer->GetFacingDir();
    Toshi::TVector3 position;
    locator->GetTranslate(position);
    AUnit* powerBox = AUnitManager::GetSingleton()->CreateUnit(ms_coPowerBoxUnitName, position, direction);
    m_oPowerBox = powerBox->m_oProxy;
    LinkBuildings(*this, *static_cast<AUnitBuilding*>(powerBox));
}
