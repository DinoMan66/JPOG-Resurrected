// AAnimatableObject: playing animations with the usual settings.
#include "AAnimatableObject.h"
#include "AActiveUnit.h"
#include "AAnimatableObjectCreateData.h"
#include "AAnimatableObjectType.h"
#include "AAnimationState.h"
#include "AAnimationSystem.h"
#include "AMoveAnimationSet.h"
#include "ARandomAnimations.h"
#include "ARootTask.h"
#include "AApplication.h"
#include "AGameController.h"
#include "TGFXFileInstanceObject.h"
#include "TLightingNode.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AAnimatableObject* __stdcall AAnimatableObject::LoadAnimatableObject(const Toshi::TCString& name, AFadeDist::Type fadeType, Toshi::TResource* parent, bool cached)
{
    AAnimatableObject* object = new AAnimatableObject();
    AAnimatableObjectCreateData data;
    data.m_oModelName = static_cast<const char*>(name);
    if (cached)
    {
        data.m_uiFlags |= AAnimatableObjectCreateData::FLAG_CACHED;
    }
    else
    {
        data.m_uiFlags &= ~AAnimatableObjectCreateData::FLAG_CACHED;
    }
    data.m_eFadeType = fadeType;
    object->Create(data, parent);
    object->SetVisible(true);
    return object;
}

void AAnimatableObject::UpdateAnims(float deltaTime, AVisibleUnit* unit)
{
    if (g_oTheApp.GetRootTask()->GetAnimationSystem())
    {
        PlayAnims(unit, m_oAnimations, 12);
    }
    m_pRandomAnimations->Update(deltaTime);
}

void AAnimatableObject::PlayAnim(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool loop, bool lockLastPose)
{
    StopAllUserAnimations(false);
    SetAutoMovementBlending(false);
    const AAnimationRef* animation = PlayAnimExplicit(state, name, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, loop ? -1.0f : AAnimationRef::DEFAULT_ANIM_LOOP, AAnimationRef::DEFAULT_NOTIFY_MODE,
        AAnimationRef::DEFAULT_ANIM_PRIORITY, AAnimationRef::DEFAULT_ANIM_BLENDIN_DURATION, AAnimationRef::DEFAULT_ANIM_BLENDOUT_DURATION, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
    if (animation && lockLastPose)
    {
        SetLockLastPose(state, name, true);
    }
}

void AAnimatableObject::PlayAnim(const ANamedAnimation& named, bool loop, bool lockLastPose)
{
    if (named.m_iState != NUM_OBJECT_ANIM_STATES)
    {
        const AAnimationRef* animation = PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(named.m_iState), named.m_oName, AAnimationRef::DEFAULT_ANIM_WEIGHT, AAnimationRef::DEFAULT_ANIM_SPEED, loop ? -1.0f : AAnimationRef::DEFAULT_ANIM_LOOP,
            AAnimationRef::DEFAULT_NOTIFY_MODE, AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.0f, 0.0f, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        if (animation && lockLastPose)
        {
            SetLockLastPose(static_cast<OBJECT_ANIM_STATES>(named.m_iState), named.m_oName, true);
        }
    }
}

const AAnimationRef* AAnimatableObject::PlayAnimExplicitInstant(OBJECT_ANIM_STATES state, unsigned int id, float weight, float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end, bool restart)
{
    AAnimationRef* animation = 0;
    if (id == 0)
    {
        return animation;
    }
    AAnimationSystem* system = g_oTheApp.GetRootTask()->GetAnimationSystem();
    AAnimationState* animState = m_pObjectType->GetState(state);
    bool pushed = PushAnim(m_oAnimations, &animation, animState, id, weight, speed, loop, looping, blendIn, blendOut, AAnimationRef::DEFAULT_LINKED_ANIM);
    if (restart)
    {
        animation->m_uiFlags |= 0x80;
    }
    if (pushed)
    {
        system->AddAnimationControlled(*animation, m_pModelInstance);
        system->ModifyAnimationParams(*animation, m_pModelInstance);
    }
    if (pushed && animation->m_pState->NeedIdleLock())
    {
        if (m_pModelInstance->m_uiFlags & 8)
        {
            m_pModelInstance->m_uiFlags &= ~8;
            m_pModelInstance->m_uiFlags |= 0x10;
            StopAnimState(static_cast<OBJECT_ANIM_STATES>(4));
            StopAnimState(static_cast<OBJECT_ANIM_STATES>(2));
            StopAnimState(static_cast<OBJECT_ANIM_STATES>(1));
            StopAnimState(static_cast<OBJECT_ANIM_STATES>(3));
        }
    }
    else
    {
        system->AddAnimationControlled(*animation, m_pModelInstance);
        system->ModifyAnimationParams(*animation, m_pModelInstance);
    }
    return animation;
}

void AAnimatableObject::SetStationaryAnim(float deltaTime, float& speed)
{
    if (m_pModelInstance->IsStationaryLockActive())
    {
        return;
    }
    if ((m_pModelInstance->m_uiFlags & 0x20) || m_pMoveNode == 0)
    {
        m_pMoveNode = 0;
        m_pModelInstance->m_uiFlags &= ~0x20;
        m_pModelInstance->m_uiFlags |= 8;
        RemoveMoveAnims();
        const AAnimationRef* animation;
        if (m_pModelInstance->m_uiFlags & 0x80)
        {
            animation = PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(4), m_pMoveSet->m_sInjuredIdle, 1.0f, 1.0f, -1.0f, false, AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.3f, 0.3f, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        }
        else
        {
            animation = PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(4), m_pMoveSet->m_sIdle, 1.0f, 1.0f, -1.0f, false, AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.3f, 0.3f, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        }
        SetMoveAnimPtr(const_cast<AAnimationRef*>(animation));
    }
}

void AAnimatableObject::SetWalkInjuredAnim(float deltaTime, float& speed)
{
    if (m_pModelInstance->IsStationaryLockActive())
    {
        return;
    }
    int direction = (m_pModelInstance->m_uiFlags & 0x4000) ? 1 : 0;
    speed = m_pModelInstance->m_unk30 * m_pModelInstance->m_fWalkAnimSpeed;
    if ((m_pModelInstance->m_uiFlags & 0x20) || m_pMoveNode == 0)
    {
        m_pMoveNode = 0;
        m_pModelInstance->m_uiFlags &= ~0x20;
        m_pModelInstance->m_uiFlags &= ~8;
        RemoveMoveAnims();
        m_pMoveAnimation = PlayAnimExplicit(static_cast<OBJECT_ANIM_STATES>(1), m_pMoveSet->m_asInjuredLoop[direction], 1.0f, speed, -1.0f, false, AAnimationRef::DEFAULT_ANIM_PRIORITY, 0.3f, 0.3f, AAnimationRef::DEFAULT_ANIM_START, AAnimationRef::DEFAULT_ANIM_END);
        SetMoveAnimPtr(const_cast<AAnimationRef*>(m_pMoveAnimation));
    }
    else
    {
        m_pMoveNode->m_pAnimation->m_fSpeed = speed;
        m_pMoveAnimation = m_pMoveNode->m_pAnimation;
    }
}
