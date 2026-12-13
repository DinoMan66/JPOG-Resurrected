// AModelRepos: the store of loaded models.
#include "AModelRepos.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AModelRepos)

void AModelRepos::PreCacheModels()
{
}

bool AModelRepos::Create(const AModelReposInitData& data)
{
    return true;
}

const AModel* AModelRepos::GetModel(unsigned int uid)
{
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
    {
        if (uid == it->m_uiUID)
            return it.Get();
    }
    return NULL;
}

int AModelRepos::GetNumVisibleInstances()
{
    int total = 0;
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
        total += it->m_iNumVisible;
    return total;
}

int AModelRepos::GetNumFreeInstances()
{
    int total = 0;
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
        total += it->m_iNumFree;
    return total;
}

const Toshi::TVector3& AModelRepos::GetRootNodeRotOffset(AModel* model)
{
    if (model)
        return model->m_oRootNodeRotOffset;
    return Toshi::TVector3::VEC_ZERO;
}

const Toshi::TVector3& AModelRepos::GetRootNodeOffset(AModel* model)
{
    if (model && model->m_pRootNodeOffset)
        return *model->m_pRootNodeOffset;
    return Toshi::TVector3::VEC_ZERO;
}
