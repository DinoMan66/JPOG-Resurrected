// ACameraMove: class registration functions of the camera moves.
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(SequenceTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(TimeScaleTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ReverseTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(DirectTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(StaticCameraTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(DynamicCameraTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(BlendInOutTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(BlendOutTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(BlendTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(AttachmentTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(HermiteTransition)

void __stdcall HermiteKey::DeinitialiseStatic()
{
}

void __stdcall HermiteKey::InitialiseStatic()
{
}

TClass& HermiteKey::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ReferenceTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS(Transition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(Camera)
} // namespace ACameraMove

ACameraMove::HermiteKey* ACameraMove::HermiteTransition::GetLastKey()
{
    return m_pLastKey;
}

ACameraMove::HermiteKey* ACameraMove::HermiteTransition::GetFirstKey()
{
    return m_pFirstKey;
}

int ACameraMove::SequenceTransition::GetNumTransitions() const
{
    return m_iNumTransitions;
}

float ACameraMove::ReverseTransition::GetLength()
{
    return m_fLength;
}

float ACameraMove::DirectTransition::GetLength()
{
    return m_fLength;
}

float ACameraMove::Camera::GetFieldOfView() const
{
    return m_fFieldOfView;
}

bool ACameraMove::AttachmentTransition::Deserialise(ASaveData&)
{
    return true;
}

bool ACameraMove::AttachmentTransition::Serialise(ASaveData&)
{
    return true;
}

bool ACameraMove::ReferenceTransition::Deserialise(ASaveData&)
{
    return true;
}

bool ACameraMove::ReferenceTransition::Serialise(ASaveData&)
{
    return true;
}

bool ACameraMove::Transition::Deserialise(ASaveData&)
{
    return true;
}

bool ACameraMove::Transition::Serialise(ASaveData&)
{
    return true;
}

void ACameraMove::DirectTransition::SetTime(float time)
{
    m_fLength = time;
}

void ACameraMove::Camera::SetFieldOfView(float fieldOfView)
{
    m_fFieldOfView = fieldOfView;
}

void ACameraMove::StaticCameraTransition::GetStartFrame(Camera& camera)
{
    camera.SetFrom(m_oCamera);
}

void ACameraMove::StaticCameraTransition::GetEndFrame(Camera& camera)
{
    camera.SetFrom(m_oCamera);
}

void ACameraMove::DirectTransition::GetStartFrame(Camera& camera)
{
    camera.SetFrom(m_oStartFrame);
}

void ACameraMove::DirectTransition::GetEndFrame(Camera& camera)
{
    camera.SetFrom(m_oEndFrame);
}

void ACameraMove::DirectTransition::SetStartFrame(const Camera& camera)
{
    m_oStartFrame.SetFrom(camera);
}

void ACameraMove::DirectTransition::SetEndFrame(const Camera& camera)
{
    m_oEndFrame.SetFrom(camera);
}

bool ACameraMove::DynamicCameraTransition::Serialise(ASaveData& data)
{
    m_oCamera.Serialise(data);
    return true;
}

void ACameraMove::Camera::GetFacing(Toshi::TQuaternion& facing) const
{
    facing = m_oFacing;
}

void ACameraMove::Camera::SetFacing(Toshi::TQuaternion const& facing)
{
    m_oFacing = facing;
}

Toshi::TVector3 const& ACameraMove::Camera::GetPosition() const
{
    return m_oPosition;
}

ACameraMove::Camera const& ACameraMove::StaticCameraTransition::GetCamera() const
{
    return m_oCamera;
}

ACameraMove::Camera& ACameraMove::StaticCameraTransition::GetCamera()
{
    return m_oCamera;
}

ACameraMove::Camera const& ACameraMove::DynamicCameraTransition::GetCamera() const
{
    return m_oCamera;
}

ACameraMove::Camera& ACameraMove::DynamicCameraTransition::GetCamera()
{
    return m_oCamera;
}

bool ACameraMove::StaticCameraTransition::Serialise(ASaveData& data)
{
    m_oCamera.Serialise(data);
    return true;
}

void ACameraMove::StaticCameraTransition::GetFrameData(float time, ACameraMove::Camera& camera)
{
    camera.SetFrom(m_oCamera);
}

float ACameraMove::StaticCameraTransition::GetLength()
{
    return 0.0f;
}

float ACameraMove::DynamicCameraTransition::GetLength()
{
    return 0.0f;
}

void ACameraMove::Camera::SetPosition(Toshi::TVector3 const& position)
{
    m_oPosition = position;
}

void ACameraMove::ReferenceTransition::SetChild(ACameraMove::Transition* child)
{
    m_pChild = child;
}

ACameraMove::Transition* ACameraMove::SequenceTransition::operator[](int index)
{
    return m_ppTransitions[index];
}

void ACameraMove::Camera::GetFacing(Toshi::TVector3& direction) const
{
    Toshi::TQuaternion::RotateVector(direction, m_oFacing, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}
