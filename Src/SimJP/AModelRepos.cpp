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
    matrix.m_f11 = -m_oDirection.z * m_fSize;
    matrix.m_f12 = 0.0f;
    matrix.m_f13 = m_oDirection.x * m_fSize;
    matrix.m_f14 = 0.0f;
    matrix.m_f21 = -m_oDirection.x * m_fSize;
    matrix.m_f22 = 0.0f;
    matrix.m_f23 = -m_oDirection.z * m_fSize;
    matrix.m_f24 = 0.0f;
    matrix.m_f31 = 0.0f;
    matrix.m_f32 = -m_fSize;
    matrix.m_f33 = 0.0f;
    matrix.m_f34 = 0.0f;
    matrix.m_f41 = m_oPosition.x;
    matrix.m_f42 = m_oPosition.y;
    matrix.m_f43 = m_oPosition.z;
    matrix.m_f44 = 1.0f;
}
