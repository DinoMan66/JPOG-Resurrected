// AHatcheryComponent: which way the notification setting can still be changed.
#include "AHatcheryComponent.h"

void AHatcheryComponent::CanModifyNotifyMode(bool& canEnable, bool& canDisable)
{
    canEnable = m_bDinoPopControlEnabled && m_bProductionEnabled && m_eNotifyMode != 0;
    canDisable = m_bDinoPopControlEnabled && m_bProductionEnabled && m_eNotifyMode != 1;
}
