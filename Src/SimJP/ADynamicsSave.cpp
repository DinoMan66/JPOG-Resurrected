// ADynamics: saving and loading.
#include "ADynamics.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool ADynamics::Serialise(ASaveData& data)
{
    g_84c3e0->SerialiseUnitProxy(data, m_oUnitProxy);
    data.PutValue("Flags", m_uiFlags);
    data.PutValue("EffectState", m_iState);
    data.PutValue("Velocity", m_oVelocity);
    data.PutValue("Yaw", m_fYaw);
    data.PutValue("Roll", m_fRoll);
    data.PutValue("Orientation", m_oOrientation);
    data.PutValue("Pos", m_oPosition);
    data.PutValue("NextPos", m_oNextPosition);
    data.PutValue("Radius", m_fCollisionRadius);
    data.PutValue("BounceFactor", m_fBounceFactor);
    data.PutValue("Friction", m_fFriction);
    data.PutValue("RollSpeedToVelocityRatio", m_fRollSpeedRatio);
    data.PutValue("YawSpeedToVelocityRatio", m_fYawSpeedRatio);
    data.PutValue("AtRest", m_bAtRest);
    return true;
}

bool ADynamics::Deserialise(ASaveData& data)
{
    g_84c3e0->DeserialiseUnitProxy(data, m_oUnitProxy);
    data.GetValue("Flags", m_uiFlags);
    data.GetValue("EffectState", m_iState);
    data.GetValue("Velocity", m_oVelocity);
    data.GetValue("Yaw", m_fYaw);
    data.GetValue("Roll", m_fRoll);
    data.GetValue("Orientation", m_oOrientation);
    data.GetValue("Pos", m_oPosition);
    data.GetValue("NextPos", m_oNextPosition);
    data.GetValue("Radius", m_fCollisionRadius);
    data.GetValue("BounceFactor", m_fBounceFactor);
    data.GetValue("Friction", m_fFriction);
    data.GetValue("RollSpeedToVelocityRatio", m_fRollSpeedRatio);
    data.GetValue("YawSpeedToVelocityRatio", m_fYawSpeedRatio);
    data.GetValue("AtRest", m_bAtRest);
    return true;
}
