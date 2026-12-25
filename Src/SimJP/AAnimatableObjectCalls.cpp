// AAnimatableObject: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#include "AAnimatableObject.h"
#include "TAnimation.h"
#include "TModel.h"
#include "TGFXFileObject.h"
#include "TGFXFileInstanceObject.h"
#include "TNewDelete.h"
#include "AGUISystem.h"
#include "AAnimationSystem.h"
#include "AAnimatableObjectType.h"
#include "AAnimationState.h"

void AAnimatableObject::SetModelSize(float size)
{
    if (m_pModelInstance != 0)
    {
        m_pModelInstance->m_fSize = size;
        SetScaleDirect(m_pModelInstance->m_fSize);
    }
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

Toshi::TSkeletonBone* AAnimatableObject::GetBoneByName(const Toshi::TCString& name)
{
    Toshi::TGFXFileInstanceObject* instance = m_pModelInstance->m_pInstanceNode->GetInstance();
    if (instance)
    {
        Toshi::TSkeleton* skeleton = instance->GetGFXFile()->GetModel()->GetSkeleton();
        for (int i = 0; i < skeleton->m_iBoneCount; i++)
        {
            Toshi::TSkeletonBone* bone = &skeleton->m_pBones[i];
            if (name.CompareNoCase(bone->m_oName.m_szName, -1) == 0)
            {
                return bone;
            }
        }
    }
    return 0;
}

void AAnimatableObject::ClearAll()
{
    StopAllUserAnimationsInstant(false);
    m_oFreeAnimations.Append(m_oAnimations);
    m_pMoveAnimation = 0;
    m_pMoveNode = 0;
    m_oNotifyList.f655000(m_oActiveNotifyList);
    DetachFromUnit(0);
    m_pModelInstance->m_unk30 = 0.0f;
    m_pModelInstance->m_unk3C = 0.0f;
    m_pModelInstance->m_uiFlags = 0x208;
    m_pModelInstance->m_eSeekState = static_cast<OBJECT_ANIM_STATES>(9);
    m_pModelInstance->m_unk50[0] = 0.0f;
    m_pModelInstance->m_unk50[1] = 0.0f;
    m_pModelInstance->m_fSeekFrame = 0.0f;
    m_pModelInstance->m_fSeekTime = 0.0f;
    m_pModelInstance->m_fSeekSpeed = 1.0f;
}
