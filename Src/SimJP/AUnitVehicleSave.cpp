// AUnitVehicle: saving.
#include "AUnitVehicle.h"
#include "ASaveData.h"

bool AUnitVehicle::Serialise(ASaveData& data)
{
    AUnitStaff::Serialise(data);
    data.PutValue("Flags", m_ucVehicleFlags);
    data.PutValue("State_Duration", m_fStateDuration);
    data.PutValue("Explode_State", m_cJeepState);
    data.PutValue("Smoke_intensity", m_fSmokeIntensity);
    data.PutValue("Fire_intensity", m_fFireIntensity);
    data.PutValue("Wheel_wobble", m_fUnk98);
    data.PutValue("Health", m_fHealth);
    data.PutValue("Wheel_turn", m_fWheelTurn);
    data.PutValue("Door_signal", m_iDoorSignal);
    data.PutValue("AllowDriveButton", m_bUserControlAllowed);
    data.PutValue("SkinTransition", m_fSkinTransition);
    AUnit::SerialiseSteeringObject(data);
    return true;
}
