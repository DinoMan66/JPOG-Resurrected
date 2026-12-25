// AModelRepos: the store of loaded models.
#include "AModelRepos.h"
#include "AAnimatableObject.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AModelRepos)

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
        total += it->m_oVisibleInstances.Count();
    return total;
}

int AModelRepos::GetNumFreeInstances()
{
    int total = 0;
    for (Toshi::TNodeList<AModel>::Iterator it = m_oModels.Begin(); it != m_oModels.End(); ++it)
        total += it->m_oFreeInstances.Count();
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

Toshi::TCString AModelRepos::GetUniqueName(AModel* model)
{
    Toshi::TCString baseName;
    Toshi::TCString name;
    GetBaseName(model->m_oName, baseName);
    int number = m_unk18++;
    name.Format("%s%d", baseName.GetString(0), number % 1000);
    return name;
}

void AModelInstanceData::GetAsMatrix(Toshi::TMatrix44& matrix)
{
    matrix.Set(-m_oDirection.z * m_fSize, 0.0f, m_oDirection.x * m_fSize, 0.0f,
               -m_oDirection.x * m_fSize, 0.0f, -m_oDirection.z * m_fSize, 0.0f,
               0.0f, -m_fSize, 0.0f, 0.0f,
               m_oPosition.x, m_oPosition.y, m_oPosition.z, 1.0f);
}
