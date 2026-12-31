// ACameraMove: class registration functions of the camera moves.
#include "ACameraMove.h"
#include "ASaveData.h"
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

TObject* __stdcall HermiteKey::CreateObjectInPlace(void* memory)
{
    return new (memory) HermiteKey;
}

TObject* __stdcall HermiteKey::CreateObject()
{
    return new HermiteKey;
}

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(ReferenceTransition)

TOSHI_DEFINE_CLASS_FUNCTIONS(Transition)

TOSHI_DEFINE_CLASS_FUNCTIONS_CONCRETE(Camera)

extern float g_8b6a5c;

Camera::Camera()
{
    m_fFieldOfView = g_8b6a5c;
}

void Camera::SetFrom(const Camera& camera)
{
    if (this != &camera)
    {
        m_oPosition = camera.m_oPosition;
        m_oFacing = camera.m_oFacing;
        m_fFieldOfView = camera.m_fFieldOfView;
    }
}

Camera& Camera::operator=(const Camera& other)
{
    SetFrom(other);
    return *this;
}

DirectTransition::DirectTransition()
{
    m_fLength = 0.0f;
}
} // namespace ACameraMove

ACameraMove::HermiteKey* ACameraMove::HermiteTransition::GetLastKey()
{
    return m_oKeys.Tail();
}

ACameraMove::HermiteKey* ACameraMove::HermiteTransition::GetFirstKey()
{
    return m_oKeys.Head();
}

int ACameraMove::SequenceTransition::GetNumTransitions() const
{
    return m_apTransitions.Count();
}

float ACameraMove::ReverseTransition::GetLength()
{
    return m_fLength;
}

float ACameraMove::DirectTransition::GetLength()
{
    return m_fLength;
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

void ACameraMove::ReferenceTransition::SetChild(ACameraMove::Transition* child)
{
    m_pChild = child;
}

ACameraMove::Transition* ACameraMove::SequenceTransition::operator[](int index)
{
    return m_apTransitions[index];
}

void ACameraMove::Camera::GetFacing(Toshi::TVector3& direction) const
{
    Toshi::TQuaternion::RotateVector(direction, m_oFacing, Toshi::TQuaternion::VEC3_ZERO_ROTATION);
}

// Save files older than class version 2 hold no camera for these transitions.
bool ACameraMove::DynamicCameraTransition::Deserialise(ASaveData& data)
{
    if (data.GetClassVersionMajor(m_sClass) >= 2)
        m_oCamera.Deserialise(data);
    return true;
}

bool ACameraMove::StaticCameraTransition::Deserialise(ASaveData& data)
{
    if (data.GetClassVersionMajor(m_sClass) >= 2)
        m_oCamera.Deserialise(data);
    return true;
}

bool ACameraMove::HermiteKey::Serialise(ASaveData& data)
{
    data.PutValue("Pos", m_vPos);
    data.PutValue("PosTang", m_vPosTang);
    data.PutValue("Orientation", m_qOrientation);
    data.PutValue("Time", m_fTime);
    data.PutValue("InnerQuadPoint", m_qInnerQuadPoint);
    return true;
}

// The inner quadrangle point was added in minor version 1 of the class; older saves don't hold it.
bool ACameraMove::HermiteKey::Deserialise(ASaveData& data)
{
    data.GetValue("Pos", m_vPos);
    data.GetValue("PosTang", m_vPosTang);
    data.GetValue("Orientation", m_qOrientation);
    data.GetValue("Time", m_fTime);
    if (data.GetClassVersionMinor(m_sClass) > 0)
        data.GetValue("InnerQuadPoint", m_qInnerQuadPoint);
    return true;
}

bool ACameraMove::SequenceTransition::Deserialise(ASaveData& data)
{
    for (int i = 0; i < m_apTransitions.Count(); i++)
    {
        delete m_apTransitions[i];
        m_apTransitions[i] = 0;
    }
    m_apTransitions.Clear();
    data.StartSubSection("PtrArray");
    int length = 0;
    data.GetValue("ArrayLength", length);
    for (int j = 0; j < length; j++)
    {
        ACameraMove::Transition* transition = 0;
        bool isNull;
        data.GetValue("IsNull", isNull);
        if (!isNull)
        {
            Toshi::TCString className;
            data.GetValue("ClassName", className);
            transition = static_cast<ACameraMove::Transition*>(Toshi::TClass::Find(className.GetString(0), &ACameraMove::Transition::m_sClass)->CreateObject());
            data.f512720(transition);
        }
        m_apTransitions.Add(transition);
    }
    data.EndSubSection("PtrArray");
    return true;
}
