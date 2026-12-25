// ALocator: the direction, the release and the bones; calls ALocatorTransform.cpp out of line.
#include "ALocator.h"
#include "ALocatorSet.h"
#include "AAnimatableObject.h"
#include "TAnimation.h"
#include "TGFXFileInstanceObject.h"
#include "TModel.h"

void ALocator::GetForward(Toshi::TVector3& direction)
{
    if (m_pModelInstance->GetSequence() == 0)
    {
        direction = Toshi::TVector3::VEC_POSX;
    }
    Toshi::TQuaternion facing;
    GetQuaternion(facing);
    Toshi::TQuaternion::RotateVector(direction, facing, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

void ALocator::ReleaseLocator()
{
    m_pModelInstance->m_pLocatorSet->ReleaseLocator(*this);
}

void ALocator::ForceBoneUpdate()
{
    m_pModelInstance->GetSequence()->GetModelInstance()->GetSkeletonInstance()->UpdateState();
}
