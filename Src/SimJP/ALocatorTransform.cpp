// ALocator: position and directions of the attachment point, from the bone and the model it belongs to.
#include "ALocator.h"
#include "AAnimatableObject.h"
#include "TGFXFileInstanceObject.h"
#include "TTransformObject.h"

void ALocator::GetTranslate(Toshi::TVector3& position)
{
    if (m_pModelInstance->GetSequence() == 0)
    {
        position = Toshi::TVector3::VEC_ZERO;
        return;
    }
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    position = transform.AsBasisVector3(3);
}

void ALocator::GetForwardX(Toshi::TVector3& direction)
{
    if (m_pModelInstance->GetSequence() == 0)
    {
        direction = Toshi::TVector3::VEC_POSX;
        return;
    }
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    direction.Set(transform.m_f11, transform.m_f12, transform.m_f13);
}

void ALocator::GetForwardY(Toshi::TVector3& direction)
{
    if (m_pModelInstance->GetSequence() == 0)
    {
        direction = Toshi::TVector3::VEC_POSY;
        return;
    }
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    const Toshi::TVector3& up = transform.AsBasisVector3(1);
    direction.Set(-up.x, -up.y, -up.z);
}

void ALocator::GetForwardZ(Toshi::TVector3& direction)
{
    if (m_pModelInstance->GetSequence() == 0)
    {
        direction = Toshi::TVector3::VEC_POSZ;
        return;
    }
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    direction.Set(transform.m_f31, transform.m_f32, transform.m_f33);
}

void ALocator::GetTranslateTest(Toshi::TVector3& position)
{
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    position = transform.AsBasisVector3(3);
}

void ALocator::GetLocalMatrix(Toshi::TMatrix44& matrix)
{
    matrix = GetUpdatedBoneTransform();
}

void ALocator::GetQuaternion(Toshi::TQuaternion& facing)
{
    Toshi::TMatrix44 bone(GetUpdatedBoneTransform());
    Toshi::TMatrix44 model;
    m_pModelInstance->GetSequence()->GetTransformObject()->GetLocalMatrix(model);
    Toshi::TMatrix44 transform;
    transform.Multiply(model, bone);
    Toshi::TMatrix44::MatToQuat(facing, transform);
}
