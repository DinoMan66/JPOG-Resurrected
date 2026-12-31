// The camera transition copy constructors (SimJP.exe). They copy the members only, without a call to the
// kernel's TObject copy constructor, so this file imports TObject's members one by one.
#define TOBJECT_MEMBER_IMPORT
#include "ACameraMove.h"
#include "TNewDelete.h"

namespace ACameraMove
{

Camera::Camera(const Camera& other)
    : Toshi::TObject(other), m_oPosition(other.m_oPosition), m_oFacing(other.m_oFacing), m_fFieldOfView(other.m_fFieldOfView)
{
}

Camera::Camera(const ACamera& camera)
{
    SetFrom(camera);
}

BlendOutTransition::BlendOutTransition(const BlendOutTransition& other)
    : BlendTransition(other)
{
}

BlendInOutTransition::BlendInOutTransition(const BlendInOutTransition& other)
    : Transition(other), m_pFirst(other.m_pFirst), m_pSecond(other.m_pSecond), m_pThird(other.m_pThird), m_fLength(other.m_fLength)
{
}

AttachmentTransition::AttachmentTransition(const AttachmentTransition& other)
    : Transition(other), m_iBone(other.m_iBone), m_pSequence(other.m_pSequence), m_iSequence(other.m_iSequence), m_pObject(other.m_pObject)
{
}

TimeScaleTransition::TimeScaleTransition(const TimeScaleTransition& other)
    : Transition(other), m_pChild(other.m_pChild), m_fTimeScale(other.m_fTimeScale), m_fInverseTimeScale(other.m_fInverseTimeScale)
{
}

ReverseTransition::ReverseTransition(const ReverseTransition& other)
    : Transition(other), m_pChild(other.m_pChild), m_fLength(other.m_fLength)
{
}

SequenceTransition::SequenceTransition(const SequenceTransition& other)
    : Transition(other), m_apTransitions(other.m_apTransitions)
{
}

} // namespace ACameraMove
