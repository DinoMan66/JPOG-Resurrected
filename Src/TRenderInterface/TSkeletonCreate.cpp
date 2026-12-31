// TSkeleton::Create: builds a skeleton with all its sequences from an imported file.
#define TRENDERINTERFACE_EXPORTS
#ifndef TQLIST_FORM
#define TQLIST_FORM 3
#endif
#include "TNewDelete.h"
#include "TAnimation.h"
#include "TDImp.h"
#include "TMath.h"
#include "TMemory.h"
#include "TSystem.h"

namespace Toshi {

// One block of memory holds everything: the skeleton, its bones, the table of the sequences and each sequence with its
// bones and their keys. align (a power of two, or 0) is what the bones are aligned to.
TSkeleton* TSkeleton::Create(TDImp* dimp, unsigned int align)
{
    TNodeList<TDImp::TBone>* boneList = dimp->m_pSkeleton->GetBoneList();
    int boneCount = boneList->Count();
    int sequenceCount = dimp->m_oSequenceSet.Count();
    int keyCount = 0;
    int rotationCount = 0;
    int translationCount = 0;
    for (TNodeList<TDBase::TSequence>::Iterator it = dimp->m_oSequenceSet.Begin(); it != dimp->m_oSequenceSet.End(); ++it)
    {
        for (TNodeList<TDBase::TKeySequence>::Iterator keySeq = it->GetKeySeqs().Begin(); keySeq != it->GetKeySeqs().End(); ++keySeq)
        {
            if (keySeq->IsTranslateAnimating())
            {
                translationCount += keySeq->GetNumKeys();
            }
            rotationCount += keySeq->GetNumKeys();
            keyCount += keySeq->GetNumKeys();
        }
    }
    int boneSize = boneCount * sizeof(TSkeletonBone);
    int size = (sizeof(TSkeletonSequence) + boneCount * (sizeof(TSkeletonSequenceBone*) + sizeof(TSkeletonSequenceBone))) * sequenceCount +
               keyCount * sizeof(TAnimationTQKey);
    if (align == 0)
    {
        size += boneSize + sequenceCount * sizeof(TSkeletonSequence*) + sizeof(TSkeleton);
    }
    else
    {
        size += boneSize + sequenceCount * sizeof(TSkeletonSequence*) + ((align + sizeof(TSkeleton) - 1) & ~(align - 1));
    }

    void* block = tmalloc(size, 0, -1);
    if (!block)
    {
        return 0;
    }
    TSkeleton* skeleton = new (block) TSkeleton;
    TSystem::MemSet(skeleton, 0, size);
    char* memory = reinterpret_cast<char*>(skeleton + 1);
    skeleton->m_iSize = size;
    skeleton->m_iBoneCount = boneCount;
    skeleton->m_iManualBoneCount = dimp->m_uiManualCount;
    skeleton->m_iSequenceCount = sequenceCount;
    skeleton->m_iAnimationMaxCount = sequenceCount < 8 ? sequenceCount : 8;
    skeleton->m_iInstanceCount = 0;
    skeleton->m_oKeyLibraryInstance.m_pLibrary = 0;
    TKeyframeLibrary* library = TKeyframeLibrary::Create("Name", translationCount, rotationCount, 0);
    TKeyframeLibraryInstance& keys = skeleton->m_oKeyLibraryInstance;
    keys.Create(library);
    if (align)
    {
        memory = reinterpret_cast<char*>((align + reinterpret_cast<unsigned int>(memory) - 1) & ~(align - 1));
    }
    skeleton->m_pBones = reinterpret_cast<TSkeletonBone*>(memory);
    TSkeletonBone* bone = skeleton->m_pBones;
    memory += boneSize;
    skeleton->m_ppSequences = reinterpret_cast<TSkeletonSequence**>(memory);
    memory += skeleton->m_iSequenceCount * sizeof(TSkeletonSequence*);

    for (TNodeList<TDImp::TBone>::Iterator databaseBone = boneList->Begin(); databaseBone != boneList->End(); ++databaseBone)
    {
        if (databaseBone->IsRootNode() == true)
        {
            bone->m_iParent = -1;
        }
        else
        {
            bone->m_iParent = skeleton->GetBoneID(databaseBone->GetParentName(), 0);
        }
        bone->m_iFlags = 0;
        bone->m_iFlags |= databaseBone->IsManual() == true ? 1 : 0;
        bone->m_oName.SetName(databaseBone->GetName());
        databaseBone->GetPose(bone->m_oRotation, bone->m_oPosition);
        TMatrix44 transform;
        transform.SetFromQuaternion(bone->m_oRotation);
        transform.SetTranslate(bone->m_oPosition);
        if (bone->m_iParent != -1)
        {
            bone->m_oTransform.Multiply(skeleton->m_pBones[bone->m_iParent].m_oTransform, transform);
        }
        else
        {
            bone->m_oTransform = transform;
        }
        bone->m_oTransformInv = bone->m_oTransform;
        bone->m_oTransformInv.InvertOrthogonal();
        bone++;
    }

    int rotation = 0;
    int translation = 0;
    int index = 0;
    for (TNodeList<TDBase::TSequence>::Iterator databaseSequence = dimp->m_oSequenceSet.Begin(); databaseSequence != dimp->m_oSequenceSet.End(); ++databaseSequence)
    {
        TSkeletonSequence* sequence = reinterpret_cast<TSkeletonSequence*>(memory);
        skeleton->m_ppSequences[index] = sequence;
        TSkeletonSequenceBone** bones = reinterpret_cast<TSkeletonSequenceBone**>(sequence + 1);
        TSkeletonSequenceBone* sequenceBone = reinterpret_cast<TSkeletonSequenceBone*>(bones + skeleton->m_iBoneCount);
        sequence->m_oName.SetName(databaseSequence->GetSeqName());
        sequence->m_iFlags = 0;
        sequence->m_eLoopMode = static_cast<TSkeletonSequence::LOOPMODE>(databaseSequence->IsLooping() == true ? 0 : 1);
        sequence->m_fLength = 0.0f;
        databaseSequence->GetNumKeySeqs(sequence->m_iUsedBoneCount);
        databaseSequence->GetKeySeqs();
        for (TNodeList<TDBase::TKeySequence>::Iterator keySeq = databaseSequence->GetKeySeqs().Begin(); keySeq != databaseSequence->GetKeySeqs().End(); ++keySeq)
        {
            bones[skeleton->GetBoneID(keySeq->GetAssociatedBoneName(), 0)] = sequenceBone;
            sequenceBone->m_iFlags = 0;
            sequenceBone->m_iFlags = keySeq->IsTranslateAnimating() == true ? 1 : 0;
            if (keySeq->IsLocked() == true)
            {
                sequenceBone->m_iFlags |= 2;
                sequence->m_iFlags |= 1;
            }
            sequenceBone->m_iKeyCount = keySeq->GetNumKeys();
            TAnimationTQKey* key = &sequenceBone->GetKey(0);
            for (TNodeList<TDBase::TKeyFrame>::Iterator frame = keySeq->GetKeys().Begin(); frame != keySeq->GetKeys().End(); ++frame)
            {
                key->m_fTime = frame->GetTime();
                if (sequenceBone->IsTranslateAnimating() == true)
                {
                    key->m_iTIndex = translation;
                    TAnimVector* to = keys.GetT(translation);
                    const TVector4& from = frame->GetTranslation();
                    to->x = from.x;
                    to->y = from.y;
                    to->z = from.z;
                    translation++;
                }
                else
                {
                    key->m_iTIndex = 0;
                }
                key->m_iQIndex = rotation;
                keys.GetQ(rotation)->Get() = frame->GetRotation();
                rotation++;
                sequence->m_fLength = TMath::Max(sequence->m_fLength, key->m_fTime);
                key++;
            }
            sequenceBone = reinterpret_cast<TSkeletonSequenceBone*>(&sequenceBone->GetKey(sequenceBone->GetKeyCount()));
        }
        memory = reinterpret_cast<char*>(sequenceBone);
        index++;
    }
    return skeleton;
}

} // namespace Toshi
