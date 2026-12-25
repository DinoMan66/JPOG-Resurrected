// AUnitVehicle: wheels.
#include "AUnitVehicle.h"
#include "AUnitManager.h"

AVisibleUnit* AUnitVehicle::LoadWheel(Toshi::TVector3& position)
{
    return static_cast<AVisibleUnit*>(AUnitManager::GetUnitManager()->CreateUnit("wheel", position, Toshi::TVector3::VEC_POSX));
}

void AUnitVehicle::SoundState_StartEngine()
{
    if (m_iEngineState == 0)
    {
        PlaySound_EngineStart();
    }
}
