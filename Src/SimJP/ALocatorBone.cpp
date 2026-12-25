// ALocator: construction, and the bone of the model that carries the locator.
#include "ALocator.h"
#include "AAnimatableObject.h"
#include "TAnimation.h"
#include "TGFXFileInstanceObject.h"
#include "TModel.h"

ALocator::ALocator()
    : m_iID(-1),
      m_uiFlags(0),
      m_pData(0),
      m_pModelInstance(0)
{
}

ALocator::~ALocator()
{
}

const Toshi::TMatrix44& ALocator::GetUpdatedBoneTransform()
{
    return m_pModelInstance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->GetBoneTransformCurrent(m_iID);
}
