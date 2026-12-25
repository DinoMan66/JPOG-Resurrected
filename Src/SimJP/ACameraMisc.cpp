// ACamera: the directions of the view.
#include "ACamera.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "TVector.h"

void ACamera::GetFacing(Toshi::TVector3& facing) const
{
    Toshi::TQuaternion::RotateVector(facing, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

void ACamera::GetHorizontalForward(Toshi::TVector3& forward) const
{
    Toshi::TQuaternion::RotateVector(forward, GetDesiredOrientation(), Toshi::TQuaternion::VEC3_ZERO_ROTATION);
    forward.y = 0.0f;
    forward.Normalise();
}
