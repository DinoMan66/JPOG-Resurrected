// AToshiAnimationSystem: the animation system built on the Toshi model code.
#include "AToshiAnimationSystem.h"
#include "AModelRepos.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AToshiAnimationSystem)

AModelRepos* AToshiAnimationSystem::GetModelRepos()
{
    return m_pModelRepos;
}

void AToshiAnimationSystem::UpdateParentBoneTransform(Toshi::TBoneObject* boneObject)
{
}

void AToshiAnimationSystem::OnDeactivate()
{
}

void AToshiAnimationSystem::OnActivate()
{
}

bool AToshiAnimationSystem::UnloadModel(const AModel* model)
{
    if (model)
        return m_pModelRepos->UnloadModel(model->m_uiUID);
    return false;
}

const Toshi::TVector3& AToshiAnimationSystem::GetRootNodeRotOffset(AModel* model)
{
    return m_pModelRepos->GetRootNodeRotOffset(model);
}

const Toshi::TVector3& AToshiAnimationSystem::GetRootNodeOffset(AModel* model)
{
    return m_pModelRepos->GetRootNodeOffset(model);
}

bool AToshiAnimationSystem::PreCacheModel(const Toshi::TCString& name)
{
    if (LoadModel(name) != 0)
    {
        return true;
    }
    return false;
}
