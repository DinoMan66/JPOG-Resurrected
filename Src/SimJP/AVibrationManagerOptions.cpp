// AVibrationManager's options: whether vibration is turned on.
#include "AVibrationManager.h"
#include "AOptions.h"

// Vibration is on while the manager's task is active, and stays as it is if
// the options do not say.
bool AVibrationManager::DeserialiseOptions(AOptions& options)
{
    bool bActive = IsActive();
    options.GetOption("Vibration_Active", bActive);
    Activate(bActive);
    return true;
}

bool AVibrationManager::SerialiseOptions(AOptions& options)
{
    bool bActive = IsActive();
    options.PutOption("Vibration_Active", bActive);
    return true;
}

bool __stdcall AVibrationManager::OnOptionLoad(AVibrationManager* manager, AOptions* options, AOptionLoadEvent* event)
{
    manager->DeserialiseOptions(*options);
    manager->SerialiseOptions(*options);
    return true;
}

bool __stdcall AVibrationManager::OnControllerChange(AVibrationManager* manager, AInputHandler* handler, AInputHandler::ControllerChangeEvent* event)
{
    manager->m_pController = static_cast<Toshi::TInputDeviceController*>(event->m_pController);
    if (manager->m_pController)
    {
        manager->Activate(manager->IsActive());
    }
    else
    {
        manager->Activate(false);
    }
    return true;
}
