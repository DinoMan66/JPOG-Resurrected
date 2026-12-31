// ATurretComponent: raising, lowering and the states of the turret.
#include "ATurretComponent.h"
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AServoMotor.h"
#include "ALocator.h"
#include "ASteer.h"
#include "AUnitBuilding.h"
#include "AUnitDinosaur.h"
#include "AUnitManager.h"
#include "AParticleSystem.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "AInstanceNode.h"
#include "ALocatorSet.h"
#include "TGFXFileInstanceObject.h"
#include "TLightingNode.h"
#include "TTransformObject.h"
#include "PPropertyValue.h"
#include "TMath.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

void ATurretComponent::ModifyTargetState(const PPropertyValue& value)
{
    if (value.GetInteger() > 0)
    {
        m_eTargetState++;
    }
    else
    {
        m_eTargetState--;
    }
    if (m_eTargetState >= 4)
    {
        m_eTargetState = 0;
    }
    if (m_eTargetState < 0)
    {
        m_eTargetState = 3;
    }
    if (m_bFollowTarget == true && m_iTurretState == TURRET_FIRING)
    {
        HideMuzzleFlashs(true);
        m_iTurretState = TURRET_IDLE;
        m_bFollowTarget = false;
    }
}

bool ATurretComponent::RaiseTurret()
{
    if (m_iTurretState == TURRET_SUBMERGED)
    {
        GetCameraUnit()->ForceAnimationPositionUpdate();
        m_fYaw = 0.02f;
        m_iTurretState = TURRET_EMERGING;
        m_unk110->CreateSound(m_pOwner->m_pUnit->m_pSteer->GetPosition());
        m_unk110->SetMotorSpeed(0.0f);
        PlayEmergAnimations(0.0f);
        return true;
    }
    return false;
}

bool ATurretComponent::LowerTurret()
{
    if (m_iTurretState != TURRET_SUBMERGED)
    {
        m_vDesiredFacing = m_vInitialFacing;
        m_bFollowTarget = false;
        m_iTurretState = TURRET_SUBMERGING;
        m_unk110->DestroySound();
        PlaySubmergAnimations(0.0f);
        HideMuzzleFlashs(true);
        return true;
    }
    return false;
}

void ATurretComponent::CreateCameraObject()
{
    Toshi::TVector3 position = m_pOwner->m_pUnit->m_pSteer->GetPosition();
    AUnit* unit = AUnitManager::GetUnitManager()->CreateUnit(m_sTurretUnitName, position, Toshi::TVector3::VEC_POSY);
    m_pCameraProxy = unit->m_oProxy;
    AttachTurretToParent();
}

void ATurretComponent::CreateMuzzleFlashObject()
{
    AActiveUnit* gun = static_cast<AActiveUnit*>(m_pCameraProxy->m_pUnit);
    m_unkD8 = gun->m_pAnimatableObject->GetLocatorSet()->GetLocator("bld_loc2");
    m_unkDC = gun->m_pAnimatableObject->GetLocatorSet()->GetLocator("bld_loc3");
    m_unkE0 = gun->m_pAnimatableObject->GetLocatorSet()->GetLocator("bld_loc5");
    m_unkE4 = gun->m_pAnimatableObject->GetLocatorSet()->GetLocator("bld_loc6");
    Toshi::TVector3 position = m_pOwner->m_pUnit->m_pSteer->GetPosition();
    position.y += 20.0f;

    // One flash for each barrel, hidden until the gun fires.
    AUnit* flash = AUnitManager::GetUnitManager()->CreateUnit(m_sMuzzleFlashUnitName, position, Toshi::TVector3::VEC_POSY);
    m_pMuzzleFlashA = flash->m_oProxy;
    static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->SetVisible(false);
    static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->AttachToUnit(gun->m_pAnimatableObject, m_unkD8, 0);
    Toshi::TGFXFileInstanceObject* instance = static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance();
    if (instance)
    {
        instance->GetTransformObject()->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(10));
    }
    flash = AUnitManager::GetUnitManager()->CreateUnit(m_sMuzzleFlashUnitName, position, Toshi::TVector3::VEC_POSY);
    m_pMuzzleFlashB = flash->m_oProxy;
    static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->SetVisible(false);
    static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->AttachToUnit(gun->m_pAnimatableObject, m_unkDC, 0);
    instance = static_cast<AActiveUnit*>(flash)->m_pAnimatableObject->GetModelInstance()->m_pInstanceNode->GetInstance();
    if (instance)
    {
        instance->GetTransformObject()->SetParent(g_oTheApp.GetRootTask()->GetGameController()->GetSceneGraphGroup(10));
    }
}

void ATurretComponent::AttachTurretToParent()
{
    AVisibleUnit* owner = static_cast<AVisibleUnit*>(m_pOwner->m_pUnit);
    AVisibleUnit* gun = static_cast<AVisibleUnit*>(m_pCameraProxy->m_pUnit);
    gun->m_pAnimatableObject->AttachToUnit(owner->m_pAnimatableObject, m_pLocator, 0);
    gun->SetVisible(true);
    gun->SetRender(true);
}

void ATurretComponent::PlayEmergAnimations(float deltaTime)
{
    GetGunAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sTurrentEmergAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    GetOwnerAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sDoorOpenAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    PlayEmergeSound(false);
}

void ATurretComponent::PlaySubmergAnimations(float deltaTime)
{
    GetGunAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sTurrentSubmergAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    GetOwnerAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sDoorCloseAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    PlayEmergeSound(true);
}

void ATurretComponent::ForceEmergedAnimations()
{
    if (m_eControlState != 1)
    {
        return;
    }
    GetGunAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sForcedOpenAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    GetOwnerAnimation()->PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(31), m_sForcedOpenAnimation, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, 0.0f, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    GetOwnerAnimation()->SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(31), m_sForcedOpenAnimation, true);
}

void ATurretComponent::Update_AIControlled(float deltaTime)
{
    switch (m_iTurretState)
    {
    case TURRET_SUBMERGED:
        DoSubmergedState(deltaTime);
        break;
    case TURRET_EMERGING:
        DoGunEmergingState(deltaTime, m_fAnimationWaitTime);
        break;
    case TURRET_IDLE:
        DoIdleState(deltaTime);
        break;
    case TURRET_TARGETTING:
        DoTargettingState(deltaTime);
        break;
    case TURRET_FIRING:
        DoFiringState(deltaTime);
        break;
    case TURRET_SUBMERGING:
        DoGunEmergingState(deltaTime, m_fAnimationWaitTime);
        break;
    case TURRET_PREPARE_TO_SUBMERGE:
        DoPrepareToSubmergeState(deltaTime);
        break;
    }
    AlignTurret();
}

void ATurretComponent::DoIdleState(float deltaTime)
{
    if (TryToFindValidTarget() == true && !GetOwnerBuilding()->IsDamagedStopWorking())
    {
        m_iTurretState = TURRET_TARGETTING;
        HideMuzzleFlashs(true);
    }
    else
    {
        m_vDesiredFacing = m_vInitialFacing;
        m_bFollowTarget = false;
        m_iTurretState = TURRET_PREPARE_TO_SUBMERGE;
        m_unk10C->DestroySound();
        HideMuzzleFlashs(true);
    }
}

void ATurretComponent::DoGunEmergingState(float deltaTime, const float& waitTime)
{
    if (m_fAnimationPlayTime > waitTime)
    {
        m_fAnimationPlayTime = 0.0f;
        switch (m_iTurretState)
        {
        case TURRET_EMERGING:
            m_unk10C->CreateSound(m_pOwner->GetUnit()->GetSteerPointer()->GetPosition());
            m_iTurretState = TURRET_TARGETTING;
            break;
        case TURRET_SUBMERGING:
            m_iTurretState = TURRET_SUBMERGED;
            break;
        }
    }
    else
    {
        m_fAnimationPlayTime += deltaTime;
    }
}

void ATurretComponent::DoPrepareToSubmergeState(float deltaTime)
{
    if (FollowTarget(deltaTime) == true)
    {
        PlaySubmergAnimations(deltaTime);
        m_iTurretState = TURRET_SUBMERGING;
    }
}

bool ATurretComponent::TryToFindValidTarget()
{
    DinoState state;
    DinoType type;
    switch (m_eTargetState)
    {
    case 0:
        return false;
    case 1:
        state = static_cast<DinoState>(2);
        type = static_cast<DinoType>(0);
        break;
    case 2:
        state = static_cast<DinoState>(2);
        type = static_cast<DinoType>(1);
        break;
    case 3:
        state = static_cast<DinoState>(2);
        type = static_cast<DinoType>(2);
        break;
    default:
        return false;
    }
    AUnitDinosaur* dinosaur = ScanForSickOrEnragedDino(state, type, true, true);
    if (dinosaur)
    {
        SetFollowTarget(dinosaur);
        return true;
    }
    return false;
}

void ATurretComponent::FireGun()
{
    AVisibleUnit* flashA = static_cast<AVisibleUnit*>(m_pMuzzleFlashA->m_pUnit);
    AVisibleUnit* flashB = static_cast<AVisibleUnit*>(m_pMuzzleFlashB->m_pUnit);
    flashA->SetVisible(m_bBarrelToggle);
    flashB->SetVisible(m_bBarrelToggle);
    m_bBarrelToggle = !m_bBarrelToggle;
}

void ATurretComponent::EjectShell()
{
    Toshi::TVector3 position;
    Toshi::TVector3 direction;
    if (m_bBarrelToggle)
    {
        m_unkE0->GetTranslate(position);
        m_unkE0->GetForwardX(direction);
    }
    else
    {
        m_unkE4->GetTranslate(position);
        m_unkE4->GetForwardX(direction);
    }
    g_oTheApp.GetRootTask()->GetGameController()->GetParticleSystem()->CreateShell(position, direction, static_cast<AParticleSystem::MESH>(16));
    PlayFireSound();
}

void ATurretComponent::HideMuzzleFlashs(bool hide)
{
    AVisibleUnit* flashA = static_cast<AVisibleUnit*>(m_pMuzzleFlashA->m_pUnit);
    AVisibleUnit* flashB = static_cast<AVisibleUnit*>(m_pMuzzleFlashB->m_pUnit);
    flashA->SetVisible(false);
    flashB->SetVisible(false);
}
