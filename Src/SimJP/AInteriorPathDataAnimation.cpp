// AInteriorPathData::SetAnimation: the animation of the building that the units on the path follow, and the bone they are at.
#include "AInteriorPath.h"
#include "AAnimatableObject.h"
#include "AUnitBuilding.h"
#include "TAnimation.h"
#include "TCString.h"
#include "TGFXFileInstanceObject.h"
#include "TGFXFileObject.h"
#include "TModel.h"

// Without the animation or without the bone the path has none
void AInteriorPathData::SetAnimation(AUnitBuilding& building, const Toshi::TCString& animationName, const Toshi::TCString& boneName)
{
    AModelInstanceData* modelInstance = building.GetAnimatableObject()->m_pModelInstance;
    if (modelInstance == 0)
    {
        return;
    }
    Toshi::TGFXFileInstanceObject* instance = modelInstance->m_pInstanceNode->GetInstance();
    if (instance == 0)
    {
        return;
    }
    if (instance->GetGFXFile() == 0)
    {
        return;
    }
    Toshi::TSkeleton* skeleton = instance->GetGFXFile()->GetModel()->GetSkeleton();
    int sequenceCount = skeleton->m_iSequenceCount;
    for (int i = 0; i < sequenceCount; i++)
    {
        Toshi::TSkeletonSequence* sequence = skeleton->m_ppSequences[i];
        if (animationName.CompareNoCase(sequence->m_oName.m_szName, -1) == 0)
        {
            m_pAnimation = sequence;
            m_iAnimation = i;
            break;
        }
    }
    if (m_pAnimation == 0)
    {
        return;
    }
    int boneCount = skeleton->m_iBoneCount;
    for (int bone = 0; bone < boneCount; bone++)
    {
        if (boneName.CompareNoCase(skeleton->m_pBones[bone].m_oName.m_szName, -1) == 0)
        {
            m_iBone = bone;
            break;
        }
    }
    if (m_iBone == -1)
    {
        m_pAnimation = 0;
        m_iAnimation = -1;
    }
}
