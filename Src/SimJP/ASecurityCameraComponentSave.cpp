// ASecurityCameraComponent: saving and loading.
#include "ASecurityCameraComponent.h"
#include "ASaveData.h"
#include "AUnitManager.h"

extern AUnitManager* g_84c3e0;

bool ASecurityCameraComponent::Serialise(ASaveData& data)
{
    unsigned char triggerOnEnragedDino = m_iDinoEnragedState;
    data.PutValue("m_eTriggerOnEnragedDino", triggerOnEnragedDino);
    unsigned char triggerOnBreakoutDetected = m_iBreakoutDetectedState;
    data.PutValue("m_eTriggerOnBreakoutDetected", triggerOnBreakoutDetected);
    data.PutValue("m_iCameraLookState", m_iCameraLookState);
    data.PutValue("m_fDSinceLastRandomLook", m_fDSinceLastRandomLook);
    data.PutValue("m_vDesiredFacing3D", m_vDesiredFacing3D);
    data.PutValue("m_vDesiredFacing", m_vDesiredFacing);
    data.PutValue("m_vCurrentFacing", m_oFacing);
    data.PutValue("m_vTarget", m_vTarget);
    data.PutValue("m_fYaw", m_fYaw);
    data.PutValue("m_fPitch", m_fPitch);
    data.PutValue("m_fDLastDinoSearch", m_fDLastDinoSearch);
    data.PutValue("m_fDLastMailPost", m_fMailTimeElapsed);
    g_84c3e0->SerialiseUnitProxy(data, m_oTargetProxy);
    return true;
}

bool ASecurityCameraComponent::Deserialise(ASaveData& data)
{
    unsigned char triggerState;
    data.GetValue("m_eTriggerOnEnragedDino", triggerState);
    m_iDinoEnragedState = triggerState;
    data.GetValue("m_eTriggerOnBreakoutDetected", triggerState);
    m_iBreakoutDetectedState = triggerState;
    data.GetValue("m_iCameraLookState", m_iCameraLookState);
    data.GetValue("m_fDSinceLastRandomLook", m_fDSinceLastRandomLook);
    data.GetValue("m_vDesiredFacing3D", m_vDesiredFacing3D);
    data.GetValue("m_vDesiredFacing", m_vDesiredFacing);
    data.GetValue("m_vCurrentFacing", m_oFacing);
    data.GetValue("m_vTarget", m_vTarget);
    data.GetValue("m_fYaw", m_fYaw);
    data.GetValue("m_fPitch", m_fPitch);
    data.GetValue("m_fDLastDinoSearch", m_fDLastDinoSearch);
    data.GetValue("m_fDLastMailPost", m_fMailTimeElapsed);
    g_84c3e0->DeserialiseUnitProxy(data, m_oTargetProxy);
    return true;
}
