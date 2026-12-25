// ATurretControlState: the constructor.
#include "AStateClasses.h"
#include "AUnitManager.h"

ATurretControlState::ATurretControlState(Toshi::TManagedPtr<AUnitProxy> unit)
    : ASecurityCameraState(unit), m_unk798(0)
{
}
