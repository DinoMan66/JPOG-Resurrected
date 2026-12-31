// ACameraMove::AttachmentTransition: the camera at one moment.
#include "ACameraMove.h"
#include "AAnimatableObject.h"
#include "AInstanceNode.h"
#include "TGFXFileInstanceObject.h"
#include "TMath.h"
#include "TTransformObject.h"

static const float s_fStartTime = 0.0f;             // name: guess (the original adds it to the time)

void ACameraMove::AttachmentTransition::GetFrameData(float time, Camera& camera)
{
    if (!m_pSequence)
    {
        return;
    }
    Toshi::TMath::Clip(time, 0.0f, GetLength());
    Toshi::TMatrix44 bone;
    GetBoneTransform(time + s_fStartTime, bone);
    Toshi::TMatrix44 transform;
    m_pObject->GetModelInstance()->GetSequence()->GetTransformObject()->GetLocalMatrix(transform);
    transform.Multiply(bone);
    Toshi::TQuaternion facing;
    Toshi::TMatrix44::MatToQuat(facing, transform);
    Toshi::TVector3 position;
    transform.GetTranslate(position);
    camera.SetFacing(facing);
    camera.SetPosition(position);
}
