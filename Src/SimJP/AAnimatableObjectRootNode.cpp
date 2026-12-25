// AAnimatableObject: where the root node of the model is.
#include "AAnimatableObject.h"
#include "AAnimationSystem.h"
#include "AApplication.h"
#include "ARootTask.h"

const Toshi::TVector3& AAnimatableObject::GetRootNodeRotOffset()
{
    return g_oApplication.GetRootTask()->GetAnimationSystem()->GetRootNodeRotOffset(m_pModelInstance->m_pInstanceNode->m_pOwnerModel);
}

const Toshi::TVector3& AAnimatableObject::GetRootNodeOffset()
{
    return g_oApplication.GetRootTask()->GetAnimationSystem()->GetRootNodeOffset(m_pModelInstance->m_pInstanceNode->m_pOwnerModel);
}
