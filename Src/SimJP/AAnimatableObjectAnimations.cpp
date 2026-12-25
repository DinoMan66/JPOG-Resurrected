// AAnimatableObject: starting and stopping animations.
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

bool AAnimatableObject::Create(AAnimatableObjectCreateData& data, Toshi::TResource* parent)
{
    if (g_oTheApp.GetRootTask()->GetAnimationSystem())
    {
        m_pModelInstance = g_oTheApp.GetRootTask()->GetAnimationSystem()->InstantiateNewModel(data, parent);
        SetScaleDirect(data.m_fModelSize);
        m_pObjectType = g_oTheApp.GetRootTask()->GetAnimationSystem()->GetAnimationMapping(data.m_oModelName);
    }
    return true;
}

const AAnimationRef* AAnimatableObject::PlayAnimState(OBJECT_ANIM_STATES state, float weight, float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetFirstAnimationID();
        if (id)
        {
            AAnimationRef* animation = 0;
            PushAnim(m_oAnimations, &animation, animState, id, weight, speed, loop, looping, blendIn, blendOut, AAnimationRef::DEFAULT_LINKED_ANIM);
            return animation;
        }
    }
    return 0;
}

const AAnimationRef* AAnimatableObject::PlayAnimExplicit(OBJECT_ANIM_STATES state, const Toshi::TCString& name, float weight, float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            AAnimationRef* animation = 0;
            PushAnim(m_oAnimations, &animation, animState, id, weight, speed, loop, looping, blendIn, blendOut, AAnimationRef::DEFAULT_LINKED_ANIM);
            return animation;
        }
    }
    return 0;
}

const AAnimationRef* AAnimatableObject::PlayAnimLinked(OBJECT_ANIM_STATES state, const Toshi::TCString& name, const Toshi::TCString& linkedName, float weight, float speed, float loop, bool looping, float priority, float blendIn, float blendOut, float start, float end)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            unsigned int linkedID = animState->GetAnimationID(linkedName);
            AAnimationRef* animation = 0;
            PushAnim(m_oAnimations, &animation, animState, id, weight, speed, loop, looping, blendIn, blendOut, linkedID);
            return animation;
        }
    }
    return 0;
}

bool AAnimatableObject::FindAnimation(const Toshi::TCString& name, OBJECT_ANIM_STATES& state, unsigned int& id)
{
    Toshi::TCString animName(name);
    state = AAnimatableObjectType::FindState(animName);
    id = 0;
    if (state != NUM_OBJECT_ANIM_STATES)
    {
        AAnimationState* animState = m_pObjectType->GetState(state);
        if (animState)
        {
            id = animState->GetAnimationID(animName);
        }
    }
    return state != NUM_OBJECT_ANIM_STATES && id != 0;
}

bool AAnimatableObject::StopAnimStateLinked(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool linked)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        AAnimationRef* animation = GetAnimFromList(m_oAnimations, state);
        if (animation)
        {
            animation->m_unk2C = animState->GetAnimationID(name);
            animation->m_uiFlags |= 0x10;
            if (linked)
            {
                animation->m_uiFlags |= 0x100;
            }
            else
            {
                animation->m_uiFlags &= ~0x100;
            }
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::StopAnimLinked(OBJECT_ANIM_STATES state, const Toshi::TCString& name, const Toshi::TCString& linkedName, bool linked)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            AAnimationRef* animation = GetAnimFromList(m_oAnimations, id);
            if (animation)
            {
                animation->m_unk2C = animState->GetAnimationID(linkedName);
                animation->m_uiFlags |= 0x10;
                if (linked)
                {
                    animation->m_uiFlags |= 0x100;
                }
                else
                {
                    animation->m_uiFlags &= ~0x100;
                }
            }
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::StopAnimExplicitInstant(OBJECT_ANIM_STATES state, const Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        AAnimationRef* animation = GetAnimFromList(m_oAnimations, animState->GetAnimationID(name));
        if (animation)
        {
            animation->m_fBlendOut = 0.0f;
            g_oTheApp.GetRootTask()->GetAnimationSystem()->StopAnimation(*animation, m_pModelInstance);
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::StopAllUserAnimationsInstant(bool immediate)
{
    Toshi::TNodeList<AAnimationRef>::Iterator it(m_oAnimations.Begin());
    Toshi::TNodeList<AAnimationRef>::Iterator end(m_oAnimations.End());
    while (it != end)
    {
        it->m_uiFlags |= 0x50;
        it->m_unk2C = 0;
        if (immediate == true)
        {
            it->m_fBlendOut = 0.0f;
        }
        g_oTheApp.GetRootTask()->GetAnimationSystem()->StopAnimation(*it.Get(), m_pModelInstance);
        ++it;
    }
    m_pModelInstance->m_uiFlags &= ~7;
    m_pRandomAnimations->Clear();
    return true;
}

bool AAnimatableObject::SetAutoMovementBlending(bool value)
{
    if (value)
    {
        m_pModelInstance->m_uiFlags &= ~0x100;
    }
    else if (!(m_pModelInstance->m_uiFlags & 0x100))
    {
        StopAllUserAnimations(false);
        m_pModelInstance->m_unk3C = 0;
        m_pModelInstance->m_uiFlags |= 0x100;
    }
    return true;
}

bool AAnimatableObject::SetAutoLinkOff(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            AAnimationRef* animation = GetAnimFromList(m_oAnimations, id);
            if (animation)
            {
                if (enable)
                {
                    animation->m_uiFlags |= 0x40;
                }
                else
                {
                    animation->m_uiFlags &= ~0x40;
                }
            }
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::SetLockLastPose(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            AAnimationRef* animation = GetAnimFromList(m_oAnimations, id);
            if (animation)
            {
                animation->m_uiFlags |= AAnimationRef::FLAG_LOCK_LAST_POSE;
                return g_oTheApp.GetRootTask()->GetAnimationSystem()->LockLastPose(enable, animation, m_pModelInstance);
            }
        }
    }
    return false;
}

bool AAnimatableObject::SetAnimParamsDirect(AAnimationRef* animation, float weight, float speed, float time)
{
    animation->m_fWeight = weight;
    animation->m_fSpeed = speed;
    AAnimationSystem* system = g_oTheApp.GetRootTask()->GetAnimationSystem();
    system->SetAnimTime(m_pModelInstance, *animation, time);
    system->SetAnimationParam(*animation, static_cast<ANIMATION_PARAM>(0), m_pModelInstance);
    system->SetAnimationParam(*animation, static_cast<ANIMATION_PARAM>(3), m_pModelInstance);
    return true;
}

float AAnimatableObject::GetAnimTime(OBJECT_ANIM_STATES state, const Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            Toshi::TNodeList<AAnimationRef>::Iterator it(m_oAnimations.Begin());
            Toshi::TNodeList<AAnimationRef>::Iterator end(m_oAnimations.End());
            while (it != end)
            {
                if (id == it->m_uiAnimationID)
                {
                    return g_oTheApp.GetRootTask()->GetAnimationSystem()->GetAnimTime(m_pModelInstance, *it.Get());
                }
                ++it;
            }
        }
    }
    return 0.0f;
}

float AAnimatableObject::GetAnimWeight(OBJECT_ANIM_STATES state, const Toshi::TCString& name)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            Toshi::TNodeList<AAnimationRef>::Iterator it(m_oAnimations.Begin());
            Toshi::TNodeList<AAnimationRef>::Iterator end(m_oAnimations.End());
            while (it != end)
            {
                if (id == it->m_uiAnimationID)
                {
                    return it->m_fWeight;
                }
                ++it;
            }
        }
    }
    return 0.0f;
}

bool AAnimatableObject::RemoveNotification(unsigned int id)
{
    Toshi::TNodeList<AnimNotifyNode>::Iterator it(m_oActiveNotifyList.Begin());
    Toshi::TNodeList<AnimNotifyNode>::Iterator end(m_oActiveNotifyList.End());
    while (it != end)
    {
        if (id == it->m_unk0C)
        {
            m_oNotifyList.InsertTail(m_oActiveNotifyList.Remove(it.Get()));
            return true;
        }
        ++it;
    }
    return false;
}

bool AAnimatableObject::IsAnimExplicitPlaying(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool looping)
{
    AAnimationState* animState = m_pObjectType->GetState(state);
    if (animState)
    {
        unsigned int id = animState->GetAnimationID(name);
        if (id)
        {
            AAnimationRef* animation = GetAnimFromList(m_oAnimations, id);
            if (animation)
            {
                if (looping == true && !(animation->m_uiFlags & AAnimationRef::FLAG_LOOPING))
                {
                    return false;
                }
                return true;
            }
        }
    }
    return false;
}

bool AAnimatableObject::DetachFromUnit(AAnimatableObject* parent)
{
    if (g_oTheApp.GetRootTask()->GetAnimationSystem())
    {
        AModelInstanceData* parentInstance = 0;
        if (parent)
        {
            parentInstance = parent->m_pModelInstance;
        }
        if (g_oTheApp.GetRootTask()->GetAnimationSystem()->DetachChildUnit(parentInstance, m_pModelInstance) == true)
        {
            m_pModelInstance->m_uiFlags &= ~0x400;
            float size = m_pModelInstance->m_fSize;
            SetScaleDirect(Toshi::TVector3(size, size, size));
            return true;
        }
    }
    return false;
}

bool AAnimatableObject::SetMaterialBlend(signed char stage0, signed char stage1, signed char stage2, signed char stage3)
{
    Toshi::TGFXFileInstanceObject* instance = m_pModelInstance->m_pInstanceNode->GetInstance();
    if (instance)
    {
        instance->SetTextureStages(stage0, stage1, stage2, stage3);
    }
    return true;
}

bool AAnimatableObject::SetMaterialBlendAlpha(unsigned char alpha0, unsigned char alpha1, unsigned char alpha2, unsigned char alpha3)
{
    Toshi::TGFXFileInstanceObject* instance = m_pModelInstance->m_pInstanceNode->GetInstance();
    if (instance)
    {
        instance->SetTextureAlphas(alpha0, alpha1, alpha2, alpha3);
    }
    return true;
}

void AAnimatableObject::RemoveMoveAnims()
{
    for (Toshi::TNodeList<AMoveAnimNode>::Iterator it = m_oMoveNodes.Begin(); it != m_oMoveNodes.End(); ++it)
    {
        if (it.Get() != m_pMoveNode && it->m_pAnimation)
        {
            it->m_pAnimation->m_uiFlags |= 0x10;
        }
    }
}

void AAnimatableObject::SetMoveAnimPtr(AAnimationRef* animation)
{
    if (animation)
    {
        if (animation->m_pMoveNode == 0)
        {
            AMoveAnimNode* node;
            if (m_oFreeMoveNodes.IsEmpty() == true)
            {
                node = new AMoveAnimNode();
            }
            else
            {
                node = m_oFreeMoveNodes.RemoveHead();
            }
            node->m_pAnimation = animation;
            animation->m_pMoveNode = node;
            m_oMoveNodes.InsertTail(node);
        }
        m_pMoveNode = animation->m_pMoveNode;
    }
    else
    {
        m_pMoveNode = 0;
    }
}

bool AAnimatableObject::AddNotification(unsigned int id)
{
    if (GetNotification(id))
    {
        return false;
    }
    AnimNotifyNode* node;
    if (m_oNotifyList.IsEmpty() == true)
    {
        node = new AnimNotifyNode();
    }
    else
    {
        node = m_oNotifyList.RemoveHead();
    }
    node->m_unk0C = id;
    m_oActiveNotifyList.InsertTail(node);
    return true;
}

void AAnimatableObject::ChangeMoveAnimationSet(const AMoveAnimationSet* set)
{
    if (set == 0)
    {
        set = &sm_oDefaultMoveSet;
    }
    if (set != m_pMoveSet)
    {
        StopAllUserAnimations(false);
        m_pMoveSet = set;
    }
}
