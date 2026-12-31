// AUnitVehicle: saving.
#include "AUnitVehicle.h"
#include "ASaveData.h"
#include "ASteer.h"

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

bool AUnitVehicle::Deserialise(ASaveData& data)
{
    AUnitStaff::Deserialise(data);
    data.GetValue("Flags", m_ucVehicleFlags);
    data.GetValue("State_Duration", m_fStateDuration);
    data.GetValue("Explode_State", m_cJeepState);
    data.GetValue("Smoke_intensity", m_fSmokeIntensity);
    data.GetValue("Fire_intensity", m_fFireIntensity);
    data.GetValue("Wheel_wobble", m_fUnk98);
    data.GetValue("Health", m_fHealth);
    data.GetValue("Wheel_turn", m_fWheelTurn);
    data.GetValue("Door_signal", m_iDoorSignal);
    data.GetValue("AllowDriveButton", m_bUserControlAllowed, m_bUserControlAllowed);
    if (data.GetClassVersionMajor(m_sClass) >= 2
        && (data.GetClassVersionMajor(m_sClass) > 2 || data.GetClassVersionMinor(m_sClass) > 0))
    {
        data.GetValue("SkinTransition", m_fSkinTransition);
    }
    AUnit::DeserialiseSteeringObject(data);
    m_unk194 = 0.0f;
    Toshi::TVector3 position = m_pSteer->GetPosition();
    m_bFrontLeftOnGround = true;
    m_unk148 = 0;
    m_unk150 = position.y;
    m_unk14C = position.y;
    m_unk184 = 0.0f;
    m_bFrontRightOnGround = true;
    m_unk158 = 0;
    m_unk160 = position.y;
    m_unk15C = position.y;
    m_unk188 = 0.0f;
    m_bRearLeftOnGround = true;
    m_unk168 = 0;
    m_unk170 = position.y;
    m_unk16C = position.y;
    m_unk18C = 0.0f;
    m_bRearRightOnGround = true;
    m_unk178 = 0;
    m_unk180 = position.y;
    m_unk17C = position.y;
    m_unk190 = 0.0f;
    return true;
}
