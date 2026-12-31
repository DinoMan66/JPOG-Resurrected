// ATurretComponent: the values of its unit type and the two motors.
#include "ATurretComponent.h"
#include "AActiveUnit.h"
#include "AParkManager.h"
#include "ASecurityManager.h"
#include "AServoMotor.h"
#include "ASteer.h"
#include "AUnitFactoryUnitType.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern float g_8c5244;
extern float g_8c5248;
extern float g_8c524c;
extern float g_8c5250;

void ATurretComponent::Initialise(AUnit& unit, const PProperties* properties)
{
    ASecurityCameraComponent::Initialise(unit, properties);
    AParkManager::GetSecurityManager()->AddCamera(this);
    m_vInitialFacing.Set(m_pOwner->m_pUnit->m_pSteer->GetFacingDir().x, m_pOwner->m_pUnit->m_pSteer->GetFacingDir().z);
    AUnitFactoryUnitType::GetUnitAttribute(m_fFireFrameDelta, "FireFrameDelta", properties);
    AUnitFactoryUnitType::GetUnitAttribute(m_fGunDamage, "GunDamage", properties);
    if (!m_unk10C)
    {
        m_unk10C = new AServoMotor;
    }
    if (!m_unk110)
    {
        m_unk110 = new AServoMotor;
    }
    m_unk10C->SetBasePitchLevel(g_8c5244);
    m_unk10C->SetMinPitchLevel(g_8c5248);
    m_unk10C->SetMaxPitchLevel(g_8c524c);
    m_unk10C->SetPitchScale(g_8c5250);
    m_unk110->SetBasePitchLevel(g_8c5244);
    m_unk110->SetMinPitchLevel(g_8c5248);
    m_unk110->SetMaxPitchLevel(g_8c524c);
    m_unk110->SetPitchScale(g_8c5250);
}
