// ABuildingCamState: keeps the context buttons up to date.
#include "AStateClasses.h"
#include "TSystem.h"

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
