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
        StopAnimState(static_cast<OBJECT_ANIM_STATES>(animation.m_iState));
    }
}

void AAnimatableObject::StopAnim(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        StopAnimExplicit(static_cast<OBJECT_ANIM_STATES>(animation.m_iState), animation.m_oName);
    }
}

bool AAnimatableObject::IsAnimStatePlaying(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        return IsAnimStatePlaying(static_cast<OBJECT_ANIM_STATES>(animation.m_iState), false);
    }
    return false;
}

bool AAnimatableObject::IsAnimPlaying(const ANamedAnimation& animation)
{
    if (animation.m_iState != 0x32)
    {
        return IsAnimExplicitPlaying(static_cast<OBJECT_ANIM_STATES>(animation.m_iState), animation.m_oName, false);
    }
    return false;
}

bool AAnimatableObject::StopAllUserAnimations(bool immediate)
{
    StopAllUserAnimationsInstant(immediate);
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
        return (m_pModelInstance->m_uiFlags & 0x10) != 0 ? true : false;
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
    g_oApplication.GetRootTask()->GetAnimationSystem()->UpdateAllBones(m_pModelInstance);
}

void AAnimatableObject::SetScaleDirect(float scale)
{
    SetScaleDirect(Toshi::TVector3(scale, scale, scale));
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

AnimNotifyNode* AAnimatableObject::GetFirstNotification()
{
    if (!m_oActiveNotifyList.IsEmpty())
    {
        return m_oActiveNotifyList.Head();
    }
    return 0;
}

// The active notification with the id, or none
AnimNotifyNode* AAnimatableObject::GetNotification(unsigned int id)
{
    Toshi::TNodeList<AnimNotifyNode>::Iterator it(m_oActiveNotifyList.Begin());
    Toshi::TNodeList<AnimNotifyNode>::Iterator end(m_oActiveNotifyList.End());
    while (it != end)
    {
        if (it->m_unk0C == id)
        {
            return it.Get();
        }
        ++it;
    }
    return 0;
}

// The animation in the list with the id, or none
AAnimationRef* AAnimatableObject::GetAnimFromList(Toshi::TNodeList<AAnimationRef>& list, unsigned int animationID)
{
    Toshi::TNodeList<AAnimationRef>::Iterator it(list.Begin());
    Toshi::TNodeList<AAnimationRef>::Iterator end(list.End());
    while (it != end)
    {
        if (it->m_uiAnimationID == animationID)
        {
            return it.Get();
        }
        ++it;
    }
    return 0;
}

void AAnimatableObject::SetQuatDirect(const Toshi::TQuaternion& rotation)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetQuatDirect(m_pModelInstance, rotation);
    }
}

void AAnimatableObject::SetEulerDirect(const Toshi::TVector3& rotation)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetEulerDirect(m_pModelInstance, rotation);
    }
}

void AAnimatableObject::SetScaleDirect(const Toshi::TVector3& scale)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetScaleDirect(m_pModelInstance, scale);
    }
}

void AAnimatableObject::GetTranslateDirect(Toshi::TVector3& translation)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->GetTranslateDirect(m_pModelInstance, translation);
    }
}

void AAnimatableObject::GetFacingDirect(Toshi::TVector3& facing)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->GetFacingDirect(m_pModelInstance, facing);
    }
}

void AAnimatableObject::SetNoTransformAttachedUnit()
{
    if (g_oApplication.GetRootTask()->GetAnimationSystem())
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetNoTransformAttachedUnit(m_pModelInstance);
    }
}

bool AAnimatableObject::SetSingleMaterial(int material)
{
    m_pModelInstance->m_ucSingleMaterial = static_cast<unsigned char>(material);
    g_oApplication.GetRootTask()->GetAnimationSystem()->UpdateMaterial(m_pModelInstance);
    return true;
}

float AAnimatableObject::GetAnimLength(AAnimationRef* animation)
{
    return g_oApplication.GetRootTask()->GetAnimationSystem()->GetAnimMaxTime(m_pModelInstance, *animation);
}

bool AAnimatableObject::GetLastLockedPose(Toshi::TCString& pose)
{
    return g_oApplication.GetRootTask()->GetAnimationSystem()->GetLastLockedPose(m_pModelInstance, pose);
}

bool AAnimatableObject::SetMoveWalkBack(bool walkBack)
{
    if (walkBack)
    {
        m_pModelInstance->m_uiFlags |= 0x4000;
    }
    else
    {
        m_pModelInstance->m_uiFlags &= ~0x4000;
    }
    m_pMoveNode = 0;
    return true;
}

bool AAnimatableObject::SeekStartHorzDirectTarget(float target, float speed)
{
    m_pModelInstance->m_fSeekFrame = target;
    m_pModelInstance->m_fSeekSpeed = speed;
    m_pModelInstance->m_uiFlags |= 3;
    m_pModelInstance->m_uiFlags &= ~4;
    return true;
}

bool AAnimatableObject::SeekStartVertDirectTarget(float target, float speed)
{
    m_pModelInstance->m_fSeekTime = target;
    m_pModelInstance->m_fSeekSpeed = speed;
    m_pModelInstance->m_uiFlags |= 3;
    m_pModelInstance->m_uiFlags &= ~4;
    return true;
}

bool AAnimatableObject::IsAnimLoaded(OBJECT_ANIM_STATES state, const Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState && animState->GetAnimationID(name))
    {
        return true;
    }
    return false;
}

bool AAnimatableObject::StopAnimExplicit(OBJECT_ANIM_STATES state, const Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        return StopAnimExplicit(state, animState->GetAnimationID(name));
    }
    return false;
}

bool AAnimatableObject::AddAnimBreakpoint(OBJECT_ANIM_STATES state, const Toshi::TCString& name, AAnimBreakpoint* breakpoint)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        return animState->AddAnimBreakpoint(name, breakpoint);
    }
    return false;
}

bool AAnimatableObject::GetNotificationAuto(unsigned int id)
{
    if (GetNotification(id))
    {
        RemoveNotification(id);
        return true;
    }
    return false;
}

bool AAnimatableObject::GetAnimName(OBJECT_ANIM_STATES state, unsigned int animationID, Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        name = animState->GetAnimName(animationID);
        return true;
    }
    return false;
}

bool AAnimatableObject::GetAnimationID(OBJECT_ANIM_STATES state, const Toshi::TCString& name, unsigned int& id)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        id = animState->GetAnimationID(name);
        if (id)
        {
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::GetRandomAnimationID(OBJECT_ANIM_STATES state, const Toshi::TCString& name, unsigned int& id)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        id = animState->GetRandomAnimationID(name);
        if (id)
        {
            return true;
        }
    }
    return false;
}

void AAnimatableObject::SetTranslateDirect(const Toshi::TVector3& translation)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetTranslateDirect(m_pModelInstance, translation);
        m_pModelInstance->m_oPosition = translation;
    }
}

void AAnimatableObject::SetFacingDirect(const Toshi::TVector3& facing)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetFacingDirect(m_pModelInstance, facing);
        m_pModelInstance->m_oDirection = facing;
    }
}

void AAnimatableObject::SetRender(bool render, bool unk)
{
    if (m_pModelInstance)
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetVisible(m_pModelInstance, render, unk);
    }
}

void AAnimatableObject::AttachToUnit(AAnimatableObject* parent, ALocator* parentLocator, ALocator* locator)
{
    if (g_oApplication.GetRootTask()->GetAnimationSystem())
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->AttachUnit(parent->m_pModelInstance, m_pModelInstance, parentLocator, locator, 0);
        // 0x400: attached to another unit's model
        m_pModelInstance->m_uiFlags |= 0x400;
    }
}

void AAnimatableObject::SetUpdateModel(bool update)
{
    if (g_oApplication.GetRootTask()->GetAnimationSystem())
    {
        g_oApplication.GetRootTask()->GetAnimationSystem()->SetUpdateModel(m_pModelInstance, update);
    }
}

AAnimationRef* AAnimatableObject::GetAnimFromList(Toshi::TNodeList<AAnimationRef>& list, OBJECT_ANIM_STATES state)
{
    for (Toshi::TNodeList<AAnimationRef>::Iterator it = list.Begin(); it != Toshi::TNodeList<AAnimationRef>::Iterator(list.End()); ++it)
    {
        if (it->m_pState->GetStateID() == state)
        {
            return it.Get();
        }
    }
    return 0;
}

AAnimationRef* AAnimatableObject::GetNextAnimFromList(Toshi::TNodeList<AAnimationRef>& list, OBJECT_ANIM_STATES state, AAnimationRef* previous)
{
    // start after the previous match
    Toshi::TNodeList<AAnimationRef>::Iterator it(previous);
    ++it;
    Toshi::TNodeList<AAnimationRef>::Iterator end(list.End());
    while (it != end)
    {
        if (it->m_pState->GetStateID() == state)
        {
            return it.Get();
        }
        ++it;
    }
    return 0;
}
