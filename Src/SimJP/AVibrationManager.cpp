// AVibrationManager: the manager of controller vibration.
#include "AVibrationManager.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AVibrationManager)

AVibrationManager* AVibrationManager::GetVibrationManager()
{
    return ms_pVibrationManager;
}

AVibrationManager* AVibrationManager::ms_pVibrationManager;

void AVibrationManager::SetFeelerPosition(const Toshi::TVector4& position)
{
    m_oFeelerPosition = position;
}
