// ABuildingCamState: keeps the context buttons up to date.
#include "AStateClasses.h"
#include "ACameraManager.h"
#include "AScopeCamera.h"
#include "TMath.h"
#include "TSystem.h"
#include "AUnit.h"
#include "AUnitBuilding.h"
#include "AUnitFactoryUnitType.h"
#include "AUnitManager.h"

extern int g_8c5608;                    // seconds

bool ABuildingCamState::OnUpdate(float deltaTime)
{
    AMiniGameState::OnUpdate(deltaTime);
    UpdateContextButtons();
    return true;
}

Toshi::TCString ABuildingCamState::GenerateLocatorName()
{
    char name[32];
    Toshi::TSystem::StringFormat(name, "%s%i", "bld_camera", m_iCamera + 1);
    return Toshi::TCString(name);
}

void ABuildingCamState::OnInsertion()
{
    AMiniGameState::OnInsertion();
    SetTimeLeft(static_cast<float>(g_8c5608));
    SetScopeCameraAttachPoint(GetOwner(), GenerateLocatorName(), false);
    SetState(static_cast<State>(2));
    AUnitFactoryUnitType* type = AUnitManager::GetUnitManager()->GetUnitType(GetOwner()->GetTypeInfo()->GetName());
    type->GetUnitAttribute(m_iNumCameras, "NumCameraLocators", "UnitSpecific");
    type->GetUnitAttribute(m_iCamera, "StartCameraLocator", "UnitSpecific");
}
