// The camera transitions that hold cameras: their copy constructors. No call to the kernel's TObject copy
// constructor, so this file imports TObject's members one by one.
#define TOBJECT_MEMBER_IMPORT
#include "ACameraMove.h"

namespace ACameraMove
{

DirectTransition::DirectTransition(const DirectTransition& other)
    : Transition(other), m_oStartFrame(other.m_oStartFrame), m_oEndFrame(other.m_oEndFrame), m_fLength(other.m_fLength)
{
}

StaticCameraTransition::StaticCameraTransition(const StaticCameraTransition& other)
    : Transition(other), m_oCamera(other.m_oCamera)
{
}

DynamicCameraTransition::DynamicCameraTransition(const DynamicCameraTransition& other)
    : Transition(other), m_oUpdateEmitter(other.m_oUpdateEmitter), m_oCamera(other.m_oCamera)
{
}

} // namespace ACameraMove
