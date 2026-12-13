// AAnimatableObject: animated model instance of a unit or building.
#include "AAnimatableObject.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "AAnimationSystem.h"
#include "AAnimatableObjectType.h"
#include "AAnimationState.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AAnimatableObject)

AAttachedTransform& AAnimatableObject::AttachedTransform()
{
    return m_pModelInstance->m_oAttachedTransform;
}

bool AAnimatableObject::IsRender()
{
    if (m_pModelInstance != 0)
    {
        return (m_pModelInstance->m_uiFlags & 0x40000) != 0;
    }
    return false;
}

bool AAnimatableObject::IsVisible()
{
    if (m_pModelInstance != 0)
    {
        return (m_pModelInstance->m_uiFlags & 0x200) != 0;
    }
    return false;
}

void AAnimatableObject::SetModelInstancePos(const Toshi::TVector3& position)
{
    m_pModelInstance->m_oPosition = position;
}

const Toshi::TVector3& AAnimatableObject::GetModelInstancePos()
{
    return m_pModelInstance->m_oPosition;
}

const Toshi::TVector3& AAnimatableObject::GetModelInstanceDir()
{
    return m_pModelInstance->m_oDirection;
}

AModelInstanceData* AAnimatableObject::GetModelInstance()
{
    return m_pModelInstance;
}

AAnimatableObjectType* AAnimatableObject::GetObjectType() const
{
    return m_pObjectType;
}

ARandomAnimations& AAnimatableObject::GetRandAnimController()
{
    return *m_pRandomAnimations;
}

float AAnimatableObject::GetRunAnimSpeed()
{
    return m_pModelInstance->m_fRunAnimSpeed;
}

float AAnimatableObject::GetWalkAnimSpeed()
{
    return m_pModelInstance->m_fWalkAnimSpeed;
}

void AAnimatableObject::StopAnimState(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        f651c60(animation.m_iState);
    }
}

void AAnimatableObject::StopAnim(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        f651b50(animation.m_iState, &animation);
    }
}

bool AAnimatableObject::IsAnimStatePlaying(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        return f652120(animation.m_iState, 0);
    }
    return false;
}

bool AAnimatableObject::IsAnimPlaying(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        return f652170(animation.m_iState, &animation, 0);
    }
    return false;
}

bool AAnimatableObject::StopAllUserAnimations(bool immediate)
{
    f651ce0(immediate);
    return true;
}

void AAnimatableObject::SetVisible(bool visible)
{
    if (m_pModelInstance != 0)
    {
        if (visible)
        {
            m_pModelInstance->m_uiFlags |= 0x200;
        }
        else
        {
            m_pModelInstance->m_uiFlags &= ~0x200;
        }
    }
}

void AAnimatableObject::PrintDebugAnimationData()
{
}

bool AAnimatableObject::IsAttached() const
{
    if ((m_pModelInstance->m_uiFlags & 0x400) != 0)
    {
        return true;
    }
    return false;
}

const Toshi::TVector3& AAnimatableObject::GetFacing()
{
    return m_pModelInstance->m_oDirection;
}

float AAnimatableObject::GetModelSize()
{
    return m_pModelInstance->m_fSize;
}

ALocatorSet* AAnimatableObject::GetLocatorSet()
{
    return m_pModelInstance->m_pLocatorSet;
}

float AAnimatableObject::GetSeekSpeed()
{
    return m_pModelInstance->m_fSeekSpeed;
}

bool AAnimatableObject::SetSeekSpeed(float speed)
{
    m_pModelInstance->m_fSeekSpeed = speed;
    return true;
}

bool AAnimatableObject::SeekEnd()
{
    m_pModelInstance->m_fSeekFrame = 0.0f;
    m_pModelInstance->m_fSeekTime = 0.0f;
    m_pModelInstance->m_uiFlags |= 0x7;
    return true;
}

bool AAnimatableObject::SeekSetAnim(OBJECT_ANIM_STATES state)
{
    m_pModelInstance->m_eSeekState = state;
    return true;
}

bool AAnimatableObject::IsMoveModeRun()
{
    if (m_pModelInstance != 0)
    {
        return m_pModelInstance->IsMoveModeRun();
    }
    return false;
}

bool AAnimatableObject::IsMoveInjured()
{
    if (m_pModelInstance != 0)
    {
        return m_pModelInstance->IsMoveInjured();
    }
    return false;
}

bool AAnimatableObject::IsStationaryLockActive()
{
    if (m_pModelInstance != 0)
    {
        return m_pModelInstance->IsStationaryLockActive();
    }
    return false;
}

bool AAnimatableObject::IsFacingLocked()
{
    if ((m_pModelInstance->m_uiFlags & 0x8000) != 0)
    {
        return true;
    }
    return false;
}

bool AAnimatableObject::SetTranslateLock(bool lock)
{
    if (lock)
    {
        m_pModelInstance->m_uiFlags |= 0x200000;
    }
    else
    {
        m_pModelInstance->m_uiFlags &= ~0x200000;
    }
    return true;
}

bool AAnimatableObject::SetFacingLock(bool lock)
{
    if (lock)
    {
        m_pModelInstance->m_uiFlags |= 0x8000;
    }
    else
    {
        m_pModelInstance->m_uiFlags &= ~0x8000;
    }
    return true;
}

bool AAnimatableObject::SetMoveInjured(bool injured)
{
    if (injured)
    {
        m_pModelInstance->m_uiFlags |= 0x80;
    }
    else
    {
        m_pModelInstance->m_uiFlags &= ~0x80;
    }
    return true;
}

bool AAnimatableObject::SetMoveMode(bool walk)
{
    if (walk)
    {
        m_pModelInstance->m_uiFlags &= ~0x40;
    }
    else
    {
        m_pModelInstance->m_uiFlags |= 0x40;
    }
    return true;
}

void AAnimatableObject::SetRunAnimSpeed(float speed)
{
    m_pModelInstance->m_fRunAnimSpeed = speed;
}

void AAnimatableObject::SetWalkAnimSpeed(float speed)
{
    m_pModelInstance->m_fWalkAnimSpeed = speed;
}

bool AAnimatableObject::RemoveAllNotifications()
{
    m_oNotifyList.f655000(m_oActiveNotifyList);
    return true;
}

bool AAnimatableObject::IsAutoMovementBlendOn()
{
    if ((m_pModelInstance->m_uiFlags & 0x100) != 0)
    {
        return false;
    }
    return true;
}

bool AAnimatableObject::StopAnimExplicit(AAnimationRef* animation)
{
    if (animation != 0)
    {
        animation->m_uiFlags |= 0x10;
        return true;
    }
    return false;
}

void AAnimatableObject::PrintAnimationsList(Toshi::TNodeList<AAnimationRef>&, int&, int, const char*)
{
}

void AAnimatableObject::SetAdjustedMoveSpeed(float, float, float, bool, float)
{
}

AAnimationSystem* AAnimatableObject::GetAnimationSystem()
{
    return g_oApplication.GetRootTask()->GetAnimationSystem();
}

void AAnimatableObject::UpdateAllBones()
{
    GetAnimationSystem()->UpdateAllBones(m_pModelInstance);
}

void AAnimatableObject::SetScaleDirect(float scale)
{
    SetScaleDirect(Toshi::TVector3(scale, scale, scale));
}

void AAnimatableObject::SetModelSize(float size)
{
    if (m_pModelInstance != 0)
    {
        m_pModelInstance->m_fSize = size;
    }
    SetScaleDirect(m_pModelInstance->m_fSize);
}

void AAnimatableObject::SetAutoBlend(bool blend)
{
    if (blend)
    {
        SetAutoMovementBlending(true);
    }
    else
    {
        StopAllUserAnimations(false);
        SetAutoMovementBlending(false);
    }
}

void AAnimatableObject::RemoveAllAnimBreakpoints()
{
    for (int i = 0; i < 50; i++)
    {
        AAnimationState* state = m_pObjectType->GetState(static_cast<OBJECT_ANIM_STATES>(i));
        if (state != 0)
        {
            state->RemoveAllAnimBreakpoints();
        }
    }
}
