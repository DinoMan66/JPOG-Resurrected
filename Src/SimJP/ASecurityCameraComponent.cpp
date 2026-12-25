// ASecurityCameraComponent: the camera of a security post.
#include "AAccessorTable.h"
#include "ABaseAccessor.h"
#include "ASecurityCameraComponent.h"
#include "TNewDelete.h"
#include "PPropertyValue.h"

TOSHI_DEFINE_CLASS_FACTORY_CONCRETE(ASecurityCameraComponent)

void ASecurityCameraComponent::ModifyBreakoutDetectedState(const PPropertyValue& value)
{
    switch (m_iBreakoutDetectedState)
    {
    case 1:
        m_iBreakoutDetectedState = 0;
        return;
    case 0:
        m_iBreakoutDetectedState = 1;
        break;
    }
}

void ASecurityCameraComponent::ModifyDinoEnragedState(const PPropertyValue& value)
{
    switch (m_iDinoEnragedState)
    {
    case 1:
        m_iDinoEnragedState = 0;
        return;
    case 0:
        m_iDinoEnragedState = 1;
        break;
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
    enabled = visible = true;
}

void ASecurityCameraComponent::CanChangeBreakoutDetectedState(bool& visible, bool& enabled)
{
    enabled = visible = true;
}

void ASecurityCameraComponent::ResetMinMailTimeElapsed_Breakout()
{
    m_fMailTimeElapsed_Breakout = 0.0f;
}

bool ASecurityCameraComponent::HasMinMailTimeElapsed_Breakout()
{
    return m_fMailTimeElapsed_Breakout > m_fMinMailTime;
}

void ASecurityCameraComponent::ResetMinMailTimeElapsed()
{
    m_fMailTimeElapsed = 0.0f;
}

bool ASecurityCameraComponent::HasMinMailTimeElapsed()
{
    return m_fMailTimeElapsed > m_fMinMailTime;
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
    return &g_8b7130;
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

// The named properties that the dialogs read and change.
void __stdcall ASecurityCameraComponent::InitialiseStatic()
{
    g_8b7130.Initialise(0);
    g_8b7130.AddAccessor("ViewCamera",
        0,
        0,
        0,
        static_cast<AAccessor::SetFunction>(&ASecurityCameraComponent::ViewCameraVision));
    g_8b7130.AddAccessor("DinoDetected",
        static_cast<AAccessor::GetFunction>(&ASecurityCameraComponent::GetDinoEnragedState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ASecurityCameraComponent::CanChangeDinoEnragedState),
        static_cast<AAccessor::SetFunction>(&ASecurityCameraComponent::ModifyDinoEnragedState));
    g_8b7130.AddAccessor("BreakoutDetected",
        static_cast<AAccessor::GetFunction>(&ASecurityCameraComponent::GetBreakoutDetectedState),
        0,
        static_cast<AAccessor::CanModifyFunction>(&ASecurityCameraComponent::CanChangeBreakoutDetectedState),
        static_cast<AAccessor::SetFunction>(&ASecurityCameraComponent::ModifyBreakoutDetectedState));
}
