// AToshiAnimationSystem: the animations of the model instances and the keyframe libraries.
#include "AToshiAnimationSystem.h"
#include "AAnimationRef.h"
#include "AApplication.h"
#include "AModelRepos.h"
#include "ARootTask.h"
#include "TAnimation.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TModel.h"
#include "TNewDelete.h"
#include "TRenderInterface.h"

extern AApplication g_oTheApp;

AAnimatableObjectType* AToshiAnimationSystem::GetAnimationMapping(const Toshi::TCString& name)
{
    for (Toshi::TNodeList<AAnimationMapping>::Iterator it = m_oMappings.Begin(); it != m_oMappings.End(); ++it)
    {
        if (it->m_oName == name)
        {
            return &it->m_oObjectType;
        }
    }
    return 0;
}

bool AToshiAnimationSystem::AddAnimationControlled(AAnimationRef& animation, AModelInstanceData* instance)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_STARTED)
    {
        return false;
    }
    if (!(animation.m_uiFlags & AAnimationRef::FLAG_ADDED))
    {
        Toshi::TSkeletonInstance* skeleton = instance->GetSequence()->GetModelInstance()->GetSkeletonInstance();
        animation.m_pAnimation = skeleton->AddAnimation(animation.m_uiAnimationID - 1, animation.m_fWeight, animation.m_fBlendIn);
        if (animation.m_uiFlags & AAnimationRef::FLAG_LOCK_LAST_POSE)
        {
            LockLastPose(true, &animation, instance);
        }
        animation.m_uiFlags |= AAnimationRef::FLAG_ADDED;
        ModifyAnimationParams(animation, instance);
        animation.m_uiFlags |= AAnimationRef::FLAG_STARTED;
    }
    return true;
}

bool AToshiAnimationSystem::RemoveAnimation(AAnimationRef& animation, AModelInstanceData* instance)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_ADDED)
    {
        if (!(animation.m_uiFlags & AAnimationRef::FLAG_STOPPED))
        {
            Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
            if (controller)
            {
                instance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->RemoveAnimation(controller, animation.m_fBlendOut);
            }
        }
        animation.m_uiFlags &= ~(AAnimationRef::FLAG_STARTED | AAnimationRef::FLAG_ADDED);
        return true;
    }
    return false;
}

bool AToshiAnimationSystem::StopAnimation(AAnimationRef& animation, AModelInstanceData* instance)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_ADDED)
    {
        if (!(animation.m_uiFlags & AAnimationRef::FLAG_STOPPED))
        {
            Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
            if (controller)
            {
                instance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->RemoveAnimation(controller, animation.m_fBlendOut);
            }
            animation.m_uiFlags |= AAnimationRef::FLAG_STOPPED;
            animation.m_uiFlags &= ~(AAnimationRef::FLAG_STARTED | AAnimationRef::FLAG_ADDED);
        }
        return true;
    }
    return false;
}

bool AToshiAnimationSystem::ModifyAnimationParams(AAnimationRef& animation, AModelInstanceData* instance)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_ADDED)
    {
        Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
        if (controller)
        {
            if (animation.m_fLoop >= 0.0f)
            {
                controller->ChangeToManaged(animation.m_fBlendOut);
            }
            controller->m_fSpeed = animation.m_fSpeed;
            if (controller->GetMode() == Toshi::TAnimation::MODE_ACTIVE)
            {
                controller->SetWeight(animation.m_fWeight);
            }
            return true;
        }
    }
    return false;
}

bool AToshiAnimationSystem::SetAnimationParam(AAnimationRef& animation, ANIMATION_PARAM param, AModelInstanceData* instance)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_ADDED)
    {
        Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
        if (controller)
        {
            switch (static_cast<int>(param))
            {
            case 0:
                if (controller->GetMode() == Toshi::TAnimation::MODE_ACTIVE)
                {
                    controller->SetWeight(animation.m_fWeight);
                }
                return true;
            case 3:
                controller->m_fSpeed = animation.m_fSpeed;
                return true;
            case 4:
                if (animation.m_fLoop >= 0.0f)
                {
                    controller->ChangeToManaged(animation.m_fBlendOut);
                }
                return true;
            }
        }
    }
    return false;
}

bool AToshiAnimationSystem::IsAnimationPlaying(AAnimationRef& animation, AModelInstanceData* instance)
{
    if (!(animation.m_uiFlags & AAnimationRef::FLAG_ADDED))
    {
        return false;
    }
    if (!(animation.m_uiFlags & AAnimationRef::FLAG_STARTED))
    {
        return false;
    }
    Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
    if (controller)
    {
        if (controller->GetMode() > Toshi::TAnimation::MODE_ACTIVE)
        {
            animation.m_uiFlags &= ~AAnimationRef::FLAG_STARTED;
            return false;
        }
        return true;
    }
    return false;
}

bool AToshiAnimationSystem::SetAnimTime(AModelInstanceData* instance, AAnimationRef& animation, float time)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_STARTED)
    {
        Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
        if (controller)
        {
            controller->SetTime(time);
            return true;
        }
    }
    return false;
}

float AToshiAnimationSystem::GetAnimTime(AModelInstanceData* instance, AAnimationRef& animation)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_STARTED)
    {
        Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
        if (controller)
        {
            return controller->GetSeqTime();
        }
    }
    return -1.0f;
}

float AToshiAnimationSystem::GetAnimMaxTime(AModelInstanceData* instance, AAnimationRef& animation)
{
    if (animation.m_uiFlags & AAnimationRef::FLAG_ADDED)
    {
        Toshi::TAnimation* controller = GetAnimController(instance, animation.m_uiAnimationID - 1);
        if (controller)
        {
            return controller->m_pInstance->GetSkeleton()->GetSequence(controller->GetSequence())->GetLength();
        }
    }
    return -1.0f;
}

float AToshiAnimationSystem::GetAnimMaxTime(AModelInstanceData* instance, unsigned int animationID)
{
    Toshi::TAnimation* controller = GetAnimController(instance, animationID - 1);
    if (controller)
    {
        return controller->m_pInstance->GetSkeleton()->GetSequence(controller->GetSequence())->GetLength();
    }
    return -1.0f;
}

bool AToshiAnimationSystem::LockLastPose(bool lock, AAnimationRef* animation, AModelInstanceData* instance)
{
    Toshi::TAnimation* controller = GetAnimController(instance, animation->m_uiAnimationID - 1);
    if (controller)
    {
        if (lock)
        {
            controller->SetUpdateStateOnRemove(true);
        }
        else
        {
            controller->SetUpdateStateOnRemove(false);
        }
        instance->m_iLockedPose = animation->m_uiAnimationID - 1;
        return true;
    }
    return false;
}

bool AToshiAnimationSystem::GetLastLockedPose(AModelInstanceData* instance, Toshi::TCString& name)
{
    Toshi::TSkeleton* skeleton = instance->GetSequence()->GetGFXFile()->GetModel()->GetSkeleton();
    if (instance->m_iLockedPose >= 0 && instance->m_iLockedPose < skeleton->m_iSequenceCount)
    {
        name = skeleton->GetSequence(instance->m_iLockedPose)->GetResourceName().GetName();
        return true;
    }
    return false;
}

Toshi::TAnimation* AToshiAnimationSystem::GetAnimController(AModelInstanceData* instance, int animation)
{
    return instance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->IsAnimating(animation);
}

const Toshi::TMatrix44& AToshiAnimationSystem::GetUpdatedBoneTransform(AModelInstanceData* instance, int bone)
{
    return instance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->GetBoneTransformCurrent(bone);
}

void AToshiAnimationSystem::UpdateAllBones(AModelInstanceData* instance)
{
    instance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->UpdateState();
}

bool AToshiAnimationSystem::LoadAnimations(AModelInstanceData* instance, const Toshi::TCString& name)
{
    AAnimatableObjectType* objectType = GetAnimationMapping(name);
    if (!objectType)
    {
        AAnimationMapping* mapping = new AAnimationMapping;
        mapping->m_oName = static_cast<const char*>(name);
        m_oMappings.InsertTail(mapping);
        objectType = &mapping->m_oObjectType;
    }
    Toshi::TSkeleton* skeleton = instance->GetSequence()->GetGFXFile()->GetModel()->GetSkeleton();
    int count = skeleton->m_iSequenceCount;
    int i = 0;
    while (i < count)
    {
        Toshi::TSkeletonSequence* sequence = skeleton->GetSequence(i);
        i++;                // the numbers of the animations start at 1
        objectType->AddAnimation(sequence->GetResourceName().GetName(), i);
    }
    return true;
}

bool AToshiAnimationSystem::LoadKeyFrameLibrary(int library)
{
    KEYFRAMELIBS keyframeLibrary = sm_aKeyFrameMatlibMap[library];
    if (keyframeLibrary == KEYFRAMELIB_NONE)
    {
        return true;
    }
    if (m_apKeyframeLibraries[keyframeLibrary])
    {
        return true;
    }
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    Toshi::TCString fileName;
    fileName.Format("Data/Models/%s.tkl", sm_aszKeyFrameLibraryNames[keyframeLibrary]);
    m_apKeyframeLibraries[keyframeLibrary] = renderer->GetKeyframeLibraryManager().LoadLibrary(fileName.GetString(0));
    bool loaded = m_apKeyframeLibraries[keyframeLibrary] != 0 ? true : false;
    return loaded;
}

bool AToshiAnimationSystem::UnLoadKeyFrameLibrary(int library)
{
    KEYFRAMELIBS keyframeLibrary = sm_aKeyFrameMatlibMap[library];
    if (keyframeLibrary == KEYFRAMELIB_NONE)
    {
        return true;
    }
    if (!m_apKeyframeLibraries[keyframeLibrary])
    {
        return true;
    }
    Toshi::TRenderInterface* renderer = g_oTheApp.GetRootTask()->GetRenderInterface();
    renderer->GetKeyframeLibraryManager().UnloadLibrary(m_apKeyframeLibraries[keyframeLibrary]);
    m_apKeyframeLibraries[keyframeLibrary] = 0;
    return true;
}
