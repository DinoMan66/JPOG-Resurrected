// TAnimation, TKeyframeLibrary, TKeyframeLibraryInstance, TKeyframeLibraryManager, TSkeleton, TSkeletonInstance: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TRENDERINTERFACE_EXPORTS
#ifndef TQLIST_FORM
#define TQLIST_FORM 3   // round 33 (+ int IsEmpty: TSkeletonInstance::UpdateTime): matches ~TSkeletonInstance / ~TKeyframeLibraryManager
#endif
#include "TNewDelete.h"
#include "TAnimation.h"
#include "TRenderInterface.h"
#include "TSystem.h"
#include "TCString.h"
#include "TFile.h"
#include "TMath.h"

namespace Toshi {

// ---------------------------------------------------------------- TSkeletonInstance (0x47c0-0x5320)
// Starts a sequence, or restarts it if it is already playing. A new animation comes from the free list; with
// none free, the base animation with the lowest weight (an overlay one if there are no base animations) is
// stopped and reused. The weight is clamped to 0..1; without a blend-in the animation starts at full weight.
TAnimation* TSkeletonInstance::AddAnimationFull(short sequence, float weight, float blendin, float blendout,
                                                unsigned int flags)  // 0x45b0
{
    TSkeleton* skeleton = m_pSkeleton;
    if (sequence >= skeleton->m_iSequenceCount)
        return 0;
    TAnimation* animation = IsAnimating(sequence);
    if (!animation)
    {
        if (m_oFreeAnimations.IsEmpty() == true)
        {
            TQList<TAnimation>* list = &m_oBaseAnimations;
            if (m_oBaseAnimations.IsEmpty() == true)
                list = &m_oOverlayAnimations;
            TQList<TAnimation>::Iterator it = list->Begin();
            animation = it;
            for (++it; it != list->End(); ++it)
            {
                if (it->m_fWeight < animation->m_fWeight)
                    animation = it;
            }
            animation->RemoveAnimation(0.0f);
        }
        else
        {
            animation = m_oFreeAnimations.Head();
        }
        animation->Remove();
        if (skeleton->m_ppSequences[sequence]->IsOverlay() == true)
        {
            m_oOverlayAnimations.InsertTail(animation);
            m_iOverlayAnimationCount++;
        }
        else
        {
            m_oBaseAnimations.InsertTail(animation);
            m_iBaseAnimationCount++;
        }
    }
    animation->m_iSequence = sequence;
    weight = TMath::Max(weight, 0.0f);
    weight = TMath::Min(weight, 1.0f);
    animation->m_iFlags = (unsigned short)flags | TAnimation::FLAG_ACTIVE;
    animation->m_iUnk10 = 0;
    animation->m_fSpeed = 1.0f;
    animation->m_fWeight = 0.0f;
    animation->m_fDestWeight = weight;
    animation->m_fTotalTime = 0.0f;
    animation->m_fSeqTime = 0.0f;
    animation->m_fBlendInSpeed = blendin;
    animation->m_fBlendOutSpeed = blendout;
    if (blendin > 0.0f)
    {
        animation->m_eMode = TAnimation::MODE_BLENDIN;
    }
    else
    {
        animation->m_fWeight = weight;
        animation->m_eMode = TAnimation::MODE_ACTIVE;
    }
    // the bones follow the animation (TAnimation::GetBones)
    TSystem::MemSet((TAnimationBone*)(animation + 1), 0, m_pSkeleton->GetAutoBoneCount() * sizeof(TAnimationBone));
    animation->m_pInstance = this;
    return animation;
}

void TSkeletonInstance::RemoveAnimation(TAnimation* animation, float blendout) // 0x47c0
{
    if (!animation)
        return;
    if (blendout > 0.0f)
    {
        animation->m_fBlendOutSpeed = blendout;
        animation->m_fDestWeight = 0.0f;
        animation->m_eMode = TAnimation::MODE_BLENDOUT;
    }
    else if (animation->IsUpdateStateOnRemove())
    {
        animation->SetUpdateStateOnRemove(false);
        animation->m_fWeight = 1.0f;
        animation->m_fBlendOutSpeed = 1.0f;
        animation->m_eMode = TAnimation::MODE_BLENDOUT;
        m_iFlags |= 1;
    }
    else
    {
        if (animation->m_pInstance->m_pSkeleton->m_ppSequences[animation->m_iSequence]->IsOverlay() == true)
            m_iOverlayAnimationCount--;
        else
            m_iBaseAnimationCount--;
        animation->m_iFlags = 0;
        animation->Remove();
        m_oFreeAnimations.InsertHead(animation);
    }
}

void TSkeletonInstance::UpdateTime(float deltaTime)                     // 0x49c0
{
    if (m_oBaseAnimations.IsEmpty() == 1 && m_oOverlayAnimations.IsEmpty() == 1)
        return;
    unsigned int frame = TRenderInterface::GetRenderer()->m_uiFrameCount;
    if (frame == m_uiLastUpdateFrame)
        return;
    m_uiLastUpdateFrame = frame;
    m_fTotalWeight = 0.0f;
    for (TQList<TAnimation>::Iterator it = m_oBaseAnimations.Begin(); it != m_oBaseAnimations.End();)
    {
        TAnimation* animation = it;
        ++it;
        if (animation->UpdateTime(deltaTime) == true)
            m_fTotalWeight += animation->m_fWeight;
    }
    for (TQList<TAnimation>::Iterator it2 = m_oOverlayAnimations.Begin(); it2 != m_oOverlayAnimations.End();)
    {
        TAnimation* animation = it2;
        ++it2;
        animation->UpdateTime(deltaTime);
    }
    if (m_iFlags & 1)
    {
        m_iFlags &= ~1;
        UpdateState();
    }
}

// ---------------------------------------------------------------- keyframe libraries (0x55e0-0x5930)
TKeyframeLibrary* TKeyframeLibrary::Create(const char* name, int tcount, int qcount, int scount) // 0x55e0
{
    int tsize = tcount * sizeof(TAnimVector);
    int qsize = qcount * sizeof(TAnimQuaternion);
    TKeyframeLibrary* library = new (tmalloc(tsize + qsize + scount * sizeof(float) + sizeof(TKeyframeLibrary), 0, -1)) TKeyframeLibrary;
    if (!library)
        return 0;
    library->m_oName.SetName(name);
    library->m_iReferenceCount = 0;
    library->m_iTCount = tcount;
    library->m_iQCount = qcount;
    library->m_iSCount = scount;
    // the key arrays follow the library in the same memory block
    library->m_pTKeys = (TAnimVector*)(library + 1);
    library->m_pQKeys = (TAnimQuaternion*)(library->m_pTKeys + tcount);
    library->m_pSKeys = (float*)(library->m_pQKeys + qcount);
    return library;
}

void TKeyframeLibraryManager::DebugDump(bool full)                      // 0x58e0
{
    for (TQList<TKeyframeLibrary>::Iterator it = m_oLibraries.Begin(); it != m_oLibraries.End(); ++it)
        it->DebugDump(full);
}

TSkeletonInstance* TSkeleton::CreateInstance(bool setBasePose)          // 0x61f0
{
    int autoCount = GetAutoBoneCount();
    int boneSize = autoCount * sizeof(TSkeletonInstanceBone);
    int animSize = autoCount * sizeof(TAnimationBone) + sizeof(TAnimation);
    int size = m_iAnimationMaxCount * animSize + boneSize + sizeof(TSkeletonInstance);
    TSkeletonInstance* inst = new (tmalloc(size, 0, -1)) TSkeletonInstance;
    if (!inst)
        return 0;
    inst->m_iFlags = 0;
    inst->m_iSize = size;
    inst->m_pSkeleton = this;
    inst->m_iOverlayAnimationCount = 0;
    inst->m_iBaseAnimationCount = 0;
    inst->m_pBones = (TSkeletonInstanceBone*)(inst + 1);
    inst->m_pAnimations = (TAnimation*)((char*)(inst + 1) + boneSize);
    inst->m_fTotalWeight = 0.0f;
    inst->m_uiLastUpdateFrame = 0;
    inst->m_iUnk38 = 0;
    TAnimation* anim = inst->m_pAnimations;
    for (int i = 0; i < m_iAnimationMaxCount; i++)
    {
        new (anim) TAnimation;
        anim->m_iFlags = 0;
        inst->m_oFreeAnimations.InsertHead(anim);
        anim = (TAnimation*)((char*)anim + animSize);
    }
    if (setBasePose == true)
        inst->SetStateFromBasePose();
    m_iInstanceCount++;
    return inst;
}

TKeyframeLibraryInstance::~TKeyframeLibraryInstance()                   // 0x68f0
{
    Destroy();
}

TSkeletonSequence* TSkeleton::GetSequence(const char* name, int length) // 0x80b0
{
    return GetSequence(GetSequenceID(name, length));
}

TSkeletonBone* TSkeleton::GetBone(const char* name, int length)         // 0x80f0
{
    return GetBone(GetBoneID(name, length));
}

TSkeletonSequence* TAnimation::GetSequencePtr()                         // 0x8740
{
    return m_pInstance->m_pSkeleton->GetSequence(m_iSequence);
}

// The transform of the bone with the ones of its parent bones applied
// A bone that never moves keeps the position of the skeleton; one without keys keeps the rotation too
unsigned short TSkeleton::GetBoneTransformLocal(int bone, int sequence, float time, unsigned short key, TMatrix44& out)
{
    TSkeletonSequenceBone* sequenceBone = m_ppSequences[sequence]->GetBone(bone);
    unsigned short currentKey = key;
    unsigned int from;
    unsigned int to;
    float fraction = sequenceBone->GetKeyPair(time, currentKey, from, to);
    if (sequenceBone->GetKeyCount() != 0) {
        TQuaternion rotation;
        TVector4 position;
        sequenceBone->IntraBlend(&m_oKeyLibraryInstance, fraction, from, to, rotation, position);
        if (!sequenceBone->IsTranslateAnimating()) {
            const TVector3& bonePosition = m_pBones[bone].m_oPosition;
            position.Set(bonePosition.x, bonePosition.y, bonePosition.z, 1.0f);
        }
        out.SetFromQuaternion(rotation);
        out.SetTranslate(position.AsVector3());
    } else {
        TSkeletonBone* skeletonBone = &m_pBones[bone];
        out.SetFromQuaternion(skeletonBone->m_oRotation);
        out.SetTranslate(skeletonBone->m_oPosition);
    }
    return currentKey;
}

void TSkeleton::GetBoneTransform(int bone, int sequence, float time, TMatrix44& out)
{
    int parent = m_pBones[bone].m_iParent;
    if (parent == -1) {
        GetBoneTransformLocal(bone, sequence, time, 0, out);
    } else {
        TMatrix44 parentTransform;
        TMatrix44 localTransform;
        GetBoneTransform(parent, sequence, time, parentTransform);
        GetBoneTransformLocal(bone, sequence, time, 0, localTransform);
        out.Multiply(parentTransform, localTransform);
    }
}

} // namespace Toshi
