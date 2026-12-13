// ASecurityCameraComponent: the camera of a security post.
#include "ASecurityCameraComponent.h"
#include "TNewDelete.h"
#include "PPropertyValue.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(ASecurityCameraComponent)

void ASecurityCameraComponent::ModifyBreakoutDetectedState(const PPropertyValue& value)
{
    if (m_iBreakoutDetectedState == 1)
    {
        m_iBreakoutDetectedState = 0;
        return;
    }
    if (m_iBreakoutDetectedState == 0)
    {
        m_iBreakoutDetectedState = 1;
    }
}

void ASecurityCameraComponent::ModifyDinoEnragedState(const PPropertyValue& value)
{
    if (m_iDinoEnragedState == 1)
    {
        m_iDinoEnragedState = 0;
        return;
    }
    if (m_iDinoEnragedState == 0)
    {
        m_iDinoEnragedState = 1;
    }
}

AUnitBuilding* ASecurityCameraComponent::GetOwnerBuilding()
{
    return reinterpret_cast<AUnitBuilding*>(m_pOwner->m_pUnit);
}

AVisibleUnit* ASecurityCameraComponent::GetCameraUnit()
{
    return reinterpret_cast<AVisibleUnit*>(m_pCameraProxy->m_pUnit);
}

const Toshi::TVector2& ASecurityCameraComponent::CameraFacing()
{
    return m_oFacing;
}

void ASecurityCameraComponent::CanChangeDinoEnragedState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

void ASecurityCameraComponent::CanChangeBreakoutDetectedState(bool& visible, bool& enabled)
{
    visible = enabled = true;
}

void ASecurityCameraComponent::ResetMinMailTimeElapsed_Breakout()
{
    m_fMailTimeElapsed_Breakout = 0.0f;
}

bool ASecurityCameraComponent::HasMinMailTimeElapsed_Breakout()
{
    return m_fMailTimeElapsed_Breakout > m_fMinMailTime ? true : false;
}

void ASecurityCameraComponent::ResetMinMailTimeElapsed()
{
    m_fMailTimeElapsed = 0.0f;
}

bool ASecurityCameraComponent::HasMinMailTimeElapsed()
{
    return m_fMailTimeElapsed > m_fMinMailTime ? true : false;
}

void ASecurityCameraComponent::ForceFacingUpdate(bool force)
{
    m_bForceFacingUpdate = force;
}

void ASecurityCameraComponent::SetMaxCameraRange(const float& range)
{
    m_fMaxCameraRange = range;
}

AAccessorTable* ASecurityCameraComponent::StaticGetAccessorTable()
{
    return reinterpret_cast<AAccessorTable*>(g_8b7130);
}

void ASecurityCameraComponent::GetDinoEnragedState(PPropertyValue& value)
{
    value = m_iDinoEnragedState;
}

void ASecurityCameraComponent::GetBreakoutDetectedState(PPropertyValue& value)
{
    value = m_iBreakoutDetectedState;
}

AAccessorTable* ASecurityCameraComponent::GetAccessorTable()
{
    return &sm_oAccessorTable;
}
