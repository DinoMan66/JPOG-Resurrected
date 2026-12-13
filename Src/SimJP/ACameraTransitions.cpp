// ACameraTransitions (SimJP.exe): construction and destruction of the camera move transitions.
#include "ACameraMove.h"

namespace ACameraMove
{

AttachmentTransition::~AttachmentTransition()
{
}

ReferenceTransition::~ReferenceTransition()
{
}

} // namespace ACameraMove

namespace ACameraMove
{

void Transition::GetStartFrame(Camera& camera)
{
    GetFrameData(0.0f, camera);
}

void Transition::GetEndFrame(Camera& camera)
{
    GetFrameData(GetLength(), camera);
}

void ReverseTransition::GetStartFrame(Camera& camera)
{
    GetFrameData(m_fLength, camera);
}

void ReverseTransition::GetEndFrame(Camera& camera)
{
    GetFrameData(0.0f, camera);
}

ReferenceTransition::ReferenceTransition(const ReferenceTransition& other) : Transition(other), m_pChild(other.m_pChild)
{
}

void ReferenceTransition::GetStartFrame(Camera& camera)
{
    m_pChild->GetStartFrame(camera);
}

void ReferenceTransition::GetEndFrame(Camera& camera)
{
    m_pChild->GetEndFrame(camera);
}

float ReferenceTransition::GetLength()
{
    return m_pChild->GetLength();
}

void ReferenceTransition::GetFrameData(float time, Camera& camera)
{
    m_pChild->GetFrameData(time, camera);
}

float TimeScaleTransition::GetLength()
{
    return m_pChild->GetLength() * m_fTimeScale;
}

float HermiteTransition::GetLength()
{
    if (m_unk14 == 0)
    {
        return 0.0f;
    }

    return m_pLastKey->m_unk38;
}

} // namespace ACameraMove
