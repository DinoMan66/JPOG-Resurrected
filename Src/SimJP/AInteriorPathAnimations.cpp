// AInteriorPath: destruction and the animations at the ends of a path.
#include "AInteriorPath.h"
#include "AInstanceNode.h"
#include "AAnimatableObject.h"
#include "TTransformObject.h"
#include "TGFXFileInstanceObject.h"
#include "AActiveUnit.h"
#include "AUnitBuilding.h"
#include "ABuildingAnimation.h"

AInteriorPath::~AInteriorPath()
{
}

void AInteriorPath::PathStartAnimation(AUnitBuilding& building, AUnit& unit)
{
    int animation = m_pData->m_cAnimationIndex;
    if (animation >= 0)
    {
        building.GetBuildingAnimation(animation).PathUserEnter(unit, m_pData->m_cAnimationPathCode);
    }
}

void AInteriorPath::PathEndAnimation(AUnitBuilding& building, AUnit& unit)
{
    int animation = m_pData->m_cAnimationIndex;
    if (animation >= 0)
    {
        building.GetBuildingAnimation(animation).PathUserExit(unit, m_pData->m_cAnimationPathCode);
    }
}

void AInteriorPath::RotateVectorForBuildingFacing(AUnitBuilding& building, Toshi::TVector3& vector)
{
    Toshi::TQuaternion rotation;
    Toshi::TTransformObject* transform = building.GetAnimatableObject()->GetModelInstance()->GetSequence()->GetTransformObject();
    if (transform->GetMode() == Toshi::TTransformObject::MODE_QUAT)
    {
        rotation = transform->GetQuat();
    }
    else if (transform->GetMode() == Toshi::TTransformObject::MODE_MATRIX)
    {
        Toshi::TMatrix44::MatToQuat(rotation, transform->GetMatrix());
    }
    else
    {
        Toshi::TVector3 euler = transform->GetEuler();
        rotation.SetFromEulerRollPitchYaw(euler.x, euler.y, euler.z);
    }
    Toshi::TQuaternion::RotateVector(vector, rotation, vector);
}
